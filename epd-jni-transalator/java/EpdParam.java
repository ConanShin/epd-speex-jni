package com.sktelecom.ap.epdjavawrapper;

public class EpdParam {
    public enum DataType {
        LINEAR_PCM16, LINEAR_PCM8, A_LAW, MU_LAW, SPEEX_STREAM, FEAT_STREAM
    }

    public int sampleRate;
    public int maxSpeechDurationSecs;
    public int timeOutSecs;
    public int pauseLengthMsecs;
    public DataType inputType;
    public DataType outputType;
}