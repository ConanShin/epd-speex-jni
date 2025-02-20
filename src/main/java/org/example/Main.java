package org.example;

import com.skt.nugu.jademarblelib.TycheSpeexEncoder;

public class Main {
    public static void main(String[] args) {
        TycheSpeexEncoder tycheSpeexEncoder = new TycheSpeexEncoder();
        tycheSpeexEncoder.release();
        SampleJNI sampleJNI = new SampleJNI();
        sampleJNI.hello();
        System.out.println("Hello world!");
    }
}