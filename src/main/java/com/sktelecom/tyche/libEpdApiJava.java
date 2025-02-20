package com.sktelecom.tyche;

public class LibEpdApiJava {
    static {
        String libPath = System.getProperty("user.dir") + "/build/libs/jni/" + System.getProperty("os.arch") + "/" + System.mapLibraryName("TycheEpdJNI");
        System.load(libPath.replace("dylib", "so"));
//        System.loadLibrary("TycheEpdJNI");
//        System.load("/Users/sum/workspace/02.AUTO/epd-test/build/libs/jni/x86/libTycheEpdJNI.so");
    }

    public native int epdJNIClientGetVersion();
}
