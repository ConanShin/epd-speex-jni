package com.sktelecom.ap.epdjavawrapper;

public class SpeexEncoder {
    static {
        String currentDirectory = System.getProperty("user.dir");
        String jniLibraryRelativePath = "/epd-jni-transalator/c/speex_encoder/";
        String architecture =  System.getProperty("os.arch");
        String libraryName = System.mapLibraryName("SpeexEncoderJNI"); // macOS = dylib, linux = so
        System.load(currentDirectory + jniLibraryRelativePath + architecture + "/" + libraryName);
    }

    public native long getSpeexHandler(int sampleRate);
    public native int releaseSpeexHandler(long speexHandler);
    public native int encode(long speexHandler, byte[] data, int size);
    public native int getEncodedData(long speexHandler, byte[] encodedData, int size);

    public static void main(String[] args) {
        SpeexEncoder speexEncoder = new SpeexEncoder();
        long speexHandler = speexEncoder.getSpeexHandler(16000);
        System.out.println("SpeexHandler: " + speexHandler);
        byte[] data = new byte[160];
        byte[] encodedData = new byte[160];
        int encodeResult = speexEncoder.encode(speexHandler, data, 160);
        System.out.println("encode result: " + encodeResult);
        speexEncoder.getEncodedData(speexHandler, encodedData, encodeResult);
        System.out.println("encoded data size: " + encodedData.length);
        int releaseResult = speexEncoder.releaseSpeexHandler(speexHandler);
        System.out.println("release result: " + releaseResult);
    }
}