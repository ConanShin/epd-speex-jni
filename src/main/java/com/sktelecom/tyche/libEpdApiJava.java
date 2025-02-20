package com.sktelecom.tyche;

public class libEpdApiJava {
    static {
        String currentDirectory = System.getProperty("user.dir");
        String jniLibraryRelativePath = "/build/libs/jni/";
        String architecture =  System.getProperty("os.arch");
        String libraryName = System.mapLibraryName("TycheEpdJNI").replace("dylib", "so"); // macOS = dylib, linux = so
        System.load(currentDirectory + jniLibraryRelativePath + architecture + "/" + libraryName);
    }
}
