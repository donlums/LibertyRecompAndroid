package com.libertyrecomp;

import java.io.*;
import java.nio.file.Files;
import java.util.*;
import java.util.zip.*;

/** Bounded, staged native save-root backups. Never touches installed game data. */
final class SaveVault {
    private static final long LIMIT=512L*1024*1024;
    private static final int MAX_FILES=8192;
    private static File root(File base){return new File(base,"LibertyRecomp/saves");}
    private static File backups(File base){return new File(base,"LibertyRecomp/save-backups");}
    static String status(File base){
        File saves=root(base); File[] children=saves.listFiles();
        File[] previous=backups(base).listFiles(File::isDirectory);
        return (children==null||children.length==0?"No local saves found":"Local save directory present")
            +"\nLocal backups: "+(previous==null?0:previous.length)
            +"\nIncludes save data, headers and native profile data.";
    }
    private static void mkdir(File f)throws IOException{if(!f.isDirectory()&&!f.mkdirs())throw new IOException("Cannot create "+f.getName());}
    private static void remove(File f){if(Files.isSymbolicLink(f.toPath())){f.delete();return;} File[] list=f.listFiles();if(list!=null)for(File ch:list)remove(ch);f.delete();}
    private static void exportTree(File dir,File f,ZipOutputStream out,long[] count)throws IOException{
        if(Files.isSymbolicLink(f.toPath()))throw new IOException("Unexpected symbolic link");
        if(f.isDirectory()){File[] list=f.listFiles();if(list==null)throw new IOException("Cannot read save directory");for(File child:list)exportTree(dir,child,out,count);return;}
        if(!f.isFile()||++count[0]>MAX_FILES)throw new IOException("Invalid save entry count");
        String name=dir.toPath().relativize(f.toPath()).toString().replace(File.separatorChar,'/');
        out.putNextEntry(new ZipEntry("saves/"+name));
        try(InputStream in=new FileInputStream(f)){byte[] buf=new byte[65536];int n;while((n=in.read(buf))!=-1){count[1]+=n;if(count[1]>LIMIT)throw new IOException("Save archive too large");out.write(buf,0,n);}}
        out.closeEntry();
    }
    static void exportSaves(File base,OutputStream destination)throws IOException{
        if(destination==null)throw new IOException("Cannot open destination");
        File saves=root(base);
        if(!saves.isDirectory())throw new IOException("No saves found");
        try(ZipOutputStream zip=new ZipOutputStream(destination)){long[] count={0,0};exportTree(saves,saves,zip,count);if(count[0]==0)throw new IOException("No saves found");}
    }
    static void importSaves(File base,InputStream source)throws IOException{
        if(source==null)throw new IOException("Cannot open archive");
        File live=root(base);mkdir(live.getParentFile());
        File stage=Files.createTempDirectory(live.getParentFile().toPath(),".save-stage-").toFile();
        try{
            int entries=0, files=0;long total=0;Set<String> names=new HashSet<>();
            String prefix=stage.getCanonicalPath()+File.separator;
            Set<String> dataPackages=new HashSet<>(), headerPackages=new HashSet<>();
            try(ZipInputStream zip=new ZipInputStream(source)){
                ZipEntry entry;byte[] buf=new byte[65536];
                while((entry=zip.getNextEntry())!=null){
                    if(++entries>MAX_FILES)throw new IOException("Too many entries");
                    String name=entry.getName();
                    if(name.equals("saves/")&&entry.isDirectory())continue;
                    if(!name.startsWith("saves/")||name.indexOf('\\')>=0)throw new IOException("Expected native saves/ backup");
                    String relative=name.substring(6);
                    if(relative.isEmpty()||relative.startsWith("/")||relative.contains(":"))throw new IOException("Invalid path");
                    for(String part:relative.split("/"))if(part.equals("..")||part.equals("."))throw new IOException("Unsafe path");
                    File target=new File(stage,relative);
                    String canonical=target.getCanonicalPath();
                    if(!canonical.startsWith(prefix)||!names.add(canonical))throw new IOException("Unsafe or duplicate path");
                    if(entry.isDirectory()){mkdir(target);continue;}
                    mkdir(target.getParentFile());
                    try(OutputStream out=new FileOutputStream(target)){int n;while((n=zip.read(buf))!=-1){total+=n;if(total>LIMIT)throw new IOException("Save archive too large");out.write(buf,0,n);}}
                    files++;
                    String[] p=relative.split("/");
                    if(p.length>=5 && p[0].matches("(?i)[0-9a-f]{16}") && p[1].matches("(?i)[0-9a-f]{8}")) {
                        String key=p[0]+"/"+p[1]+"/";
                        if(p[2].equals("00000001"))dataPackages.add(key+p[3]);
                        if(p.length==5&&p[2].equals("Headers")&&p[3].equals("00000001")&&p[4].endsWith(".header"))
                            headerPackages.add(key+p[4].substring(0,p[4].length()-7));
                    }
                }
            }
            dataPackages.retainAll(headerPackages);
            if(files==0||dataPackages.isEmpty())throw new IOException("A matching native save package and header are required");
            swap(base,stage);
        }finally{if(stage.exists())remove(stage);}
    }
    private static void swap(File base,File stage)throws IOException{
        File live=root(base), history=backups(base);mkdir(history);
        File backup=new File(history,"backup-"+System.currentTimeMillis()+"-"+UUID.randomUUID());
        boolean had=live.exists();
        if(had&&!live.renameTo(backup))throw new IOException("Could not back up current saves");
        if(!stage.renameTo(live)){
            if(had&&!backup.renameTo(live))throw new IOException("Restore failed; original retained at "+backup.getName());
            throw new IOException("Restore failed; original restored");
        }
    }
    static void restorePrevious(File base)throws IOException{
        File[] list=backups(base).listFiles(File::isDirectory);
        if(list==null||list.length==0)throw new IOException("No previous backup");
        Arrays.sort(list,Comparator.comparing(File::getName).reversed());
        swap(base,list[0]);
    }
}
