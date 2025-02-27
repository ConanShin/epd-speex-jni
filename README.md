1. Java로 header 파일 만들기
   ```shell
   javac -h . epi-jni-translator/java/SpeexEncoder.java
   ```
2. speex encoder JNI 라이브러리 생성
   1. 디렉토리 이동
        ```sh
        cd speex-jni-translator
        ```
   2. c 파일 기반으로 o 파일 생성
        ```sh
        gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/darwin" -fPIC -c c/speex_encoder/speex_encoder.c -o speex_encoder.o
        ```
   3. o 파일과 필요한 라이브러리 링크해서 dylib 파일 생성
        ```sh
        gcc -shared -fPIC -o libSpeexEncoderJNI.dylib speex_encoder.o -lstdc++ -L./c/tyche -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
        ```
2. epd JNI 라이브러리 생성
   1. 디렉토리 이동
        ```sh
        cd epd-jni-translator
        ```
   2. c 파일 기반으로 o 파일 생성
        ```sh
        gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/darwin" -fPIC -c c/endpoint_detector/endpoint_detector.c -o endpoint_detector.o
        ```
   3. o 파일과 필요한 라이브러리 링크해서 dylib 파일 생성
        ```sh
        gcc -shared -fPIC -o libEndpointDetectorJNI.dylib endpoint_detector.o -lstdc++ -L./c/tyche -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
        ```
   4. dylib 파일 epd-test 프로젝트 소스로 이동
        - src/jniLibs/{arch}
        - 3번에서 mac은 dylib파일 linux는 so파일을 생성
   5. dylib파일을 만들기 위해 사용했던 java 파일을 프로젝트 소스로 이동