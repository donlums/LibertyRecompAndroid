package com.libertyrecomp;
import java.io.*;
import java.nio.file.*;
import java.util.*;
public final class TouchTuningTest {
    private static void check(boolean ok,String message){if(!ok)throw new AssertionError(message);}
    public static void main(String[] args)throws Exception{
        Path dir=Files.createTempDirectory("touch-test");
        File f=dir.resolve("touch.ini").toFile();
        check("1.25".equals(TouchTuning.read(f)[0]),"large default");
        String[] p=TouchTuning.sanitize(new String[]{"NaN","12","-2","0.2","9","Infinity","7","1","1","0"});
        check(Float.parseFloat(p[0])==1.25f && Float.parseFloat(p[1])==1f && Float.parseFloat(p[2])==0.1f,"bounds");
        check("0".equals(p[6])&&"1".equals(p[8]),"boolean validation");
        Files.write(f.toPath(),Arrays.asList("liberty-touch 1","preferences 1.25 0.78 1.0 0.35 1.0 1.0 0 1 0 1","placement 1 2 0 0 1 0.5 0.5 0.1"));
        TouchTuning.write(f,p);
        check(Files.readAllLines(f.toPath()).stream().anyMatch(x->x.startsWith("placement ")),"placement preserved");
        check(Arrays.equals(p,TouchTuning.read(f)),"round trip");
        TouchTuning.reset(f);
        check(Files.readAllLines(f.toPath()).size()==2,"reset removes placements");
        Files.writeString(f.toPath(),"wrong-version\npreferences 1.8 1 1 1 1 1 1 1 1 1\n");
        check("1.25".equals(TouchTuning.read(f)[0]),"invalid header fallback");
        Files.delete(f.toPath());Files.delete(dir);
        System.out.println("Touch settings: all regression checks passed");
    }
}
