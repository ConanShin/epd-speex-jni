package org.example;

public class SampleJNI {
    static {
        String currentDirectory = System.getProperty("user.dir");
        String jniLibraryRelativePath = "/build/libs/jni/";
        String architecture =  System.getProperty("os.arch");
        String libraryName = System.mapLibraryName("SampleJNI"); // macOS = dylib, linux = so
        System.load(currentDirectory + jniLibraryRelativePath + architecture + "/" + libraryName);
    }
    public native void hello();
}
