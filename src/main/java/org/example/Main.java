package org.example;

import com.sktelecom.ap.epdjavawrapper.EndpointDetector;
import com.sktelecom.ap.epdjavawrapper.SpeexEncoder;

import java.io.IOException;
import java.io.InputStream;
import java.net.URL;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;

public class Main {
    public static void main(String[] args) throws IOException {
        System.out.println(System.getProperty("java.library.path"));
//        LibEpdApiJava libEpdApiJava = new LibEpdApiJava();
//        libEpdApiJava.epdJNIClientGetVersion();
        SpeexEncoder speexEncoder = new SpeexEncoder();
        long speexHandler = speexEncoder.getSpeexHander(16000);
        System.out.println("Handler address: " + speexHandler);
        SampleJNI sampleJNI = new SampleJNI();
        sampleJNI.hello();
        EndpointDetector endpointDetector = new EndpointDetector();
        endpointDetector.epd_client_set_log(true);
        EndpointDetector.EpdParam epdParam = new EndpointDetector.EpdParam(
                16000,  // sample_rate
                10,     // max_speech_duration_secs
                5,      // time_out_secs
                500,    // pause_length_msecs
                EndpointDetector.EpdDataType.EPD_DATA_TYPE_LINEAR_PCM16,
                EndpointDetector.EpdDataType.EPD_DATA_TYPE_SPEEX_STREAM
        );
        URL url = EndpointDetector.class.getClassLoader().getResource("skt_epd_model.raw");
        System.out.println(url.getPath());
        long epdHandler = endpointDetector.epd_client_start(url.getPath().getBytes(), epdParam);
        System.out.println("epd handler: " + epdHandler);
        int frameSize = endpointDetector.epd_frame_data_size();
        System.out.println("frame size: " + frameSize);
        int released = endpointDetector.epd_client_release(epdHandler);
        System.out.println("released: " + released);
    }

    public static byte[] loadResourceAsBytes(String resourcePath) throws IOException {
        URL url = EndpointDetector.class.getClass().getClassLoader().getResource(resourcePath);
        return url.getPath().getBytes();
    }
}