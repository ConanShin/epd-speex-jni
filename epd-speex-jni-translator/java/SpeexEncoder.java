package com.sktelecom.ap.epdjavawrapper;

public class SpeexEncoder {
    static {
        String currentDirectory = System.getProperty("user.dir");
        String jniLibraryRelativePath = "/epd-speex-jni-translator/c/speex_encoder/";
        String architecture =  System.getProperty("os.arch");
        String libraryName = System.mapLibraryName("SpeexEncoderJNI"); // macOS = dylib, linux = so
        System.load(currentDirectory + jniLibraryRelativePath + architecture + "/" + libraryName);
    }

    public native long getSpeexHandler(int sampleRate);
    public native int releaseSpeexHandler(long speexHandler);
    public native int encode(long speexHandler, byte[] data, int size);
    public native int getEncodedData(long speexHandler, byte[] encodedData, int size);
}