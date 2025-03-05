1. 필요 라이브러리 설치
    - Ubuntu
    ```shell
    sudo apt update
    sudo apt install build-essential
    ```
   - alpine
    ```shell
    apk add gcc musl-dev
    apk add --no-cache libstdc++ build-base
    ```
2. Java로 header 파일 만들기
   ```shell
   javac -h . epi-jni-translator/java/SpeexEncoder.java
   ```
3. speex encoder JNI 라이브러리 생성
    1. 디렉토리 이동
         ```sh
         cd speex-jni-translator
         ```
    2. [speex_encoder.c](epd-jni-transalator/c/speex_encoder/speex_encoder.c) 파일 include 구문 수정
       ```
       #include "../tyche/include/libEpdApi.h"
       위 구문을 epd-jni-translator/tyche/ 하위에 맞게 수정
       예를 들어 linux의 amd64(x86_64)라면
       #include "../tyche/linux/amd64/include/libEpdApi.h"
       ```
    3. c 파일 기반으로 o 파일 생성
        - linux
             ```sh
             gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/linux" -fPIC -c c/speex_encoder/speex_encoder.c -o speex_encoder.o
             ```
        - macOS
             ```sh
             gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/darwin" -fPIC -c c/speex_encoder/speex_encoder.c -o speex_encoder.o
             ```
    4. o 파일과 필요한 라이브러리 링크해서 jni 라이브러리 생성 (-L 뒤에 linux/aarch64 부분은 맞는 아키텍처로 수정)
        - linux
          ```sh
          gcc -shared -fPIC -o libSpeexEncoderJNI.so speex_encoder.o -lstdc++ -L./c/tyche/linux/aarch64 -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
          ```
        - macOS
          ```sh
          gcc -shared -fPIC -o libSpeexEncoderJNI.dylib speex_encoder.o -lstdc++ -L./c/tyche/macOS -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
          ```
4. epd JNI 라이브러리 생성
    1. 디렉토리 이동
         ```sh
         cd epd-jni-translator
         ```
    2. [endpoint_detector.c](epd-jni-transalator/c/endpoint_detector/endpoint_detector.c) 파일 include 구문 수정
       ```
       #include "../tyche/include/libEpdApi.h"
       위 구문을 epd-jni-translator/tyche/ 하위에 맞게 수정
       예를 들어 linux의 amd64(x86_64)라면
       #include "../tyche/linux/amd64/include/libEpdApi.h"
       ```
    3. c 파일 기반으로 o 파일 생성
        - linux
             ```sh
             gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/linux" -fPIC -c c/endpoint_detector/endpoint_detector.c -o endpoint_detector.o
             ```
        - macOS
             ```sh
             gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/darwin" -fPIC -c c/endpoint_detector/endpoint_detector.c -o endpoint_detector.o
             ```
    4. o 파일과 필요한 라이브러리 링크해서 jni 라이브러리 생성 (-L 뒤에 linux/aarch64 부분은 맞는 아키텍처로 수정)
        - linux
            ```sh
            gcc -shared -fPIC -o libEndpointDetectorJNI.so endpoint_detector.o -lstdc++ -L./c/tyche/linux/aarch64 -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
            ```
        - macOS
          ```sh
          gcc -shared -fPIC -o libEndpointDetectorJNI.dylib endpoint_detector.o -lstdc++ -L./c/tyche/macOS -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
          ```
    5. jni 라이브러리 파일 epd-test 프로젝트 소스로 이동
        - src/jniLibs/{arch}
        - 4번에서 mac은 dylib파일 linux는 so파일을 생성
5. 라이브러리를 만들기 위해 사용했던 java 클래스를 프로젝트 소스로 이동