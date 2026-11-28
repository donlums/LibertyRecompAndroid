package com.libertyrecomp;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.util.*;

final class TouchTuning {
    private static final String[] DEFAULT={"1.25","0.78","1.0","0.35","1.0","1.0","0","1","0","1"};
    static String[] read(File file){
        try{for(String line:Files.readAllLines(file.toPath(),StandardCharsets.UTF_8)){
            if(!line.startsWith("preferences "))continue;
            String[] p=line.substring(12).trim().split("\\s+");
            if(p.length!=10)break;
            for(int i=0;i<6;i++)if(!Float.isFinite(Float.parseFloat(p[i])))return DEFAULT.clone();
            return p;
        }}catch(Exception ignored){}
        return DEFAULT.clone();
    }
    static void write(File file,String[] p)throws IOException{
        List<String> lines=new ArrayList<>();lines.add("liberty-touch 1");lines.add("preferences "+String.join(" ",p));
        if(file.isFile())for(String line:Files.readAllLines(file.toPath(),StandardCharsets.UTF_8))
            if(line.startsWith("placement "))lines.add(line);
        store(file,lines);
    }
    static void reset(File file)throws IOException{store(file,Arrays.asList("liberty-touch 1","preferences "+String.join(" ",DEFAULT)));}
    private static void store(File f,List<String> lines)throws IOException{
        Files.createDirectories(f.getParentFile().toPath());
        File temp=new File(f.getParentFile(),".touch-controls-"+UUID.randomUUID());
        try{Files.write(temp.toPath(),lines,StandardCharsets.UTF_8);
            Files.move(temp.toPath(),f.toPath(),StandardCopyOption.REPLACE_EXISTING,StandardCopyOption.ATOMIC_MOVE);
        }finally{temp.delete();}
    }
}
