package com.libertyrecomp;

import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.util.*;

final class TouchTuning {
    private static final String[] DEFAULT={"1.25","0.78","1.0","0.35","1.0","1.0","0","1","0","1"};
    private static final float[] MIN={0.65f,0.2f,0.1f,0.05f,0.1f,0.1f};
    private static final float[] MAX={1.8f,1f,3f,1.5f,3f,3f};
    private static final long MAX_BYTES=256*1024;
    private static final int MAX_PLACEMENTS=1024;

    static String[] sanitize(String[] input) {
        String[] result=DEFAULT.clone();
        if(input==null || input.length!=result.length)return result;
        for(int i=0;i<6;i++){
            try {
                float v=Float.parseFloat(input[i]);
                if(Float.isFinite(v))result[i]=Float.toString(Math.max(MIN[i],Math.min(MAX[i],v)));
            } catch(RuntimeException ignored){}
        }
        for(int i=6;i<10;i++){
            if("1".equals(input[i]) || "0".equals(input[i]))result[i]=input[i];
        }
        return result;
    }

    static String[] read(File file){
        try{
            List<String> lines=readLines(file);
            if(lines.isEmpty() || !"liberty-touch 1".equals(lines.get(0).trim()))return DEFAULT.clone();
            for(String line:lines){
                if(line.startsWith("preferences "))return sanitize(line.substring(12).trim().split("\\s+"));
            }
        }catch(IOException ignored){}
        return DEFAULT.clone();
    }

    private static List<String> readLines(File file)throws IOException{
        if(!file.isFile())return Collections.emptyList();
        if(Files.size(file.toPath())>MAX_BYTES)throw new IOException("Touch settings exceed size limit");
        return Files.readAllLines(file.toPath(),StandardCharsets.UTF_8);
    }

    static void write(File file,String[] p)throws IOException{
        List<String> lines=new ArrayList<>();
        lines.add("liberty-touch 1");
        lines.add("preferences "+String.join(" ",sanitize(p)));
        List<String> old=readLines(file);
        if(!old.isEmpty() && "liberty-touch 1".equals(old.get(0).trim())){
            int count=0;
            for(String line:old){
                if(line.startsWith("placement ") && line.length()<=256 && count<MAX_PLACEMENTS){
                    lines.add(line);count++;
                }
            }
        }
        store(file,lines);
    }

    static void reset(File file)throws IOException{
        store(file,Arrays.asList("liberty-touch 1","preferences "+String.join(" ",DEFAULT)));
    }

    private static void store(File f,List<String> lines)throws IOException{
        File parent=f.getAbsoluteFile().getParentFile();
        Files.createDirectories(parent.toPath());
        Path temp=Files.createTempFile(parent.toPath(),".touch-controls-",".tmp");
        try{
            Files.write(temp,lines,StandardCharsets.UTF_8);
            Files.move(temp,f.toPath(),StandardCopyOption.REPLACE_EXISTING,StandardCopyOption.ATOMIC_MOVE);
        }finally{Files.deleteIfExists(temp);}
    }
}
