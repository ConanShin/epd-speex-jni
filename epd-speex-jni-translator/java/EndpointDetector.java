package com.sktelecom.ap.epdjavawrapper;

public class EndpointDetector {
    static {
        String currentDirectory = System.getProperty("user.dir");
        String jniLibraryRelativePath = "/epd-speex-jni-translator/c/endpoint_detector/";
        String architecture =  System.getProperty("os.arch");
        String libraryName = System.mapLibraryName("EndpointDetectorJNI");
        System.load(currentDirectory + jniLibraryRelativePath + architecture + "/" + libraryName);
    }

    // 상수 정의 (C 헤더와 동일한 값 유지)
    public static final int EPD_SAMPLE_RATE = 16000;
    public static final int EPD_SAMPLE_BITS = 16;
    public static final int EPD_CHANNEL = 1;
    public static final int EPD_FRAME_SIZE_MSEC = 10;

    // 데이터 타입 열거형 (C enum과 매핑)
    public enum EpdDataType {
        EPD_DATA_TYPE_LINEAR_PCM16,
        EPD_DATA_TYPE_LINEAR_PCM8,
        EPD_DATA_TYPE_A_LAW,
        EPD_DATA_TYPE_MU_LAW,
        EPD_DATA_TYPE_SPEEX_STREAM,
        EPD_DATA_TYPE_FEAT_STREAM
    }


    // 상태 열거형 (C enum과 1:1 매칭)
    public enum EpdStatus {
        EPD_INVALID_HANDLE(-1),
        EPD_START_DETECTING(0),
        EPD_START_DETECTED(1),
        EPD_END_DETECTED(2),
        EPD_END_DETECTING(3),
        EPD_TIMEOUT(4),
        EPD_MAXSPEECH(5),
        EPD_END_CHECK(6);

        private final int value;

        EpdStatus(int value) {
            this.value = value;
        }

        public static EpdStatus valueOf(int value) {
            for (EpdStatus status : values()) {
                if (status.value == value) {
                    return status;
                }
            }
            return EPD_INVALID_HANDLE;
        }

        public int getValue() {
            return value;
        }
    }

    // C 구조체와 정확히 매핑되는 레코드
    public record EpdParam(
            int sample_rate,              // C 구조체 필드명과 동일
            int max_speech_duration_secs, // C: max_speech_duration_secs
            int time_out_secs,            // C: time_out_secs
            int pause_length_msecs,       // C: pause_length_msecs
            EpdDataType input_type,       // C: input_type
            EpdDataType output_type       // C: output_type
    ) {}

    // 네이티브 메서드명을 C 함수명과 1:1 매칭
    public native long epd_client_start(String model_file, EpdParam param);
    public native int epd_client_release(long handle);
    public native int epd_client_run(long handle, byte[] data, int size);
    public native int epd_client_get_output_size(long handle);
    public native byte[] epd_client_get_output(long handle, int buffer_size);
    public native void epd_client_set_log(boolean enable);

    // 헬퍼 메서드 (C 매크로 계산 로직 반영)
    public int epd_frame_data_size() {
        return (EPD_SAMPLE_RATE * EPD_SAMPLE_BITS * EPD_CHANNEL / 8)
                * EPD_FRAME_SIZE_MSEC / 1000;
    }

    // 샘플 코드도 C 인터페이스에 맞게 수정
    public static void main(String[] args) {
        EndpointDetector detector = new EndpointDetector();
        EpdParam param = new EpdParam(
                16000,  // sample_rate
                10,     // max_speech_duration_secs
                5,      // time_out_secs
                500,    // pause_length_msecs
                EpdDataType.EPD_DATA_TYPE_LINEAR_PCM16,
                EpdDataType.EPD_DATA_TYPE_LINEAR_PCM16
        );

        String model_file = "/Users/1112846/workspace/3.auto/epd-test/epd-speex-jni-translator/c/endpoint_detector/skt_epd_model.raw";
        System.out.println("init handler");
        long handle = detector.epd_client_start(model_file, param);
        System.out.println("Handle: " + handle);
        byte[] audioFrame = new byte[detector.epd_frame_data_size()];

        while (true) {
            int status = detector.epd_client_run(handle, audioFrame, audioFrame.length);
            EpdStatus epdStatus = EpdStatus.valueOf(status);
            System.out.println("Status: " + epdStatus);
            if (epdStatus == EpdStatus.EPD_END_DETECTED) {
                int outputSize = detector.epd_client_get_output_size(handle);
                byte[] output = detector.epd_client_get_output(handle, outputSize);
            }
        }
    }
}
