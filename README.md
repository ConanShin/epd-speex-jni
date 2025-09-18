## Tyche Speex/EPD JNI 빌드 가이드

### 지원 OS/아키텍처
- Linux: amd64, aarch64
- macOS: x86_64, aarch64

---
1. 필요 라이브러리 설치
    - Ubuntu
    ```shell
    sudo apt update
    sudo apt install build-essential
    ```
   - Alpine
    ```shell
    apk add gcc musl-dev
    apk add --no-cache libstdc++ build-base
    ```
2. Java로 JNI 헤더 만들기
   ```shell
   javac -h . epd-speex-jni-translator/java/SpeexEncoder.java
   javac -h . epd-speex-jni-translator/java/EndpointDetector.java
   ```
3. Speex Encoder JNI 라이브러리 생성
    1. 디렉토리 이동
         ```sh
         cd epd-speex-jni-translator
         ```
   2. [speex_encoder.c](epd-speex-jni-translator/c/speex_encoder/speex_encoder.c) 파일 include 구문 수정
      ```
      #include "../tyche/include/libSpeexApi.h"
      위 구문을 epd-speex-jni-translator/tyche/ 하위에 맞게 수정
      예를 들어 linux의 amd64(x86_64)라면
      #include "../tyche/linux/amd64/include/libSpeexApi.h"
      ```
   3. C 파일 컴파일(.o 생성)
       - Linux
             ```sh
             gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/linux" -fPIC -c c/speex_encoder/speex_encoder.c -o speex_encoder.o
             ```
       - macOS
             ```sh
             gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/darwin" -fPIC -c c/speex_encoder/speex_encoder.c -o speex_encoder.o
             ```
   4. 링크(공유 라이브러리 생성)  (-L 뒤 아키텍처 경로는 환경에 맞게 수정)
       - Linux
          ```sh
          gcc -shared -fPIC -o libSpeexEncoderJNI.so speex_encoder.o -lstdc++ -L./c/tyche/linux/aarch64 -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
          ```
        - macOS
          ```sh
          gcc -dynamiclib -fPIC -o libSpeexEncoderJNI.dylib speex_encoder.o -lstdc++ -L./c/tyche/macOS -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
          ```
    5. 아키텍처 폴더로 배치(Java 로더 경로와 일치시킴)
       - Java는 `/epd-speex-jni-translator/c/speex_encoder/{os.arch}/` 경로에서 로드합니다.
       - 예시
         ```sh
         # os.arch 값에 맞춰 폴더 생성 (예: aarch64, x86_64)
         mkdir -p c/speex_encoder/aarch64
         mv libSpeexEncoderJNI.* c/speex_encoder/aarch64/
         ```
4. EPD JNI 라이브러리 생성
    1. 디렉토리 이동
         ```sh
         cd epd-speex-jni-translator
         ```
    2. [endpoint_detector.c](epd-speex-jni-translator/c/endpoint_detector/endpoint_detector.c) 파일 include 구문 수정
       ```
       #include "../tyche/include/libEpdApi.h"
       위 구문을 epd-speex-jni-translator/tyche/ 하위에 맞게 수정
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
          gcc -dynamiclib -fPIC -o libEndpointDetectorJNI.dylib endpoint_detector.o -lstdc++ -L./c/tyche/macOS -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup
          ```
    5. 아키텍처 폴더로 배치(Java 로더 경로와 일치시킴)
       - Java는 `/epd-speex-jni-translator/c/endpoint_detector/{os.arch}/` 경로에서 로드합니다.
       - 예시
         ```sh
         mkdir -p c/endpoint_detector/aarch64
         mv libEndpointDetectorJNI.* c/endpoint_detector/aarch64/
         ```

6. (선택) `src/main/jniLibs` 경로 사용 시
   - Gradle `java.library.path`로 로드하려면 산출물을 `src/main/jniLibs/{arch}/`에 배치하고,
   - Java 코드의 `System.load(...)` 대신 `System.loadLibrary(...)` 또는 경로를 `build/libs/jni`로 맞춰 사용하세요.

7. 라이브러리를 만들기 위해 사용했던 Java 클래스를 프로젝트 소스로 이동

---

### macOS(aarch64) 빌드/배치 예시
아래 예시는 현재 저장소 구조 그대로 macOS(aarch64)에서 Speex/EPD JNI를 빌드하고 배치하는 명령입니다.

```sh
# 1) 컴파일
gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/darwin" -fPIC \
  -c epd-speex-jni-translator/c/speex_encoder/speex_encoder.c \
  -o epd-speex-jni-translator/c/speex_encoder/speex_encoder.o

gcc -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/darwin" -fPIC \
  -c epd-speex-jni-translator/c/endpoint_detector/endpoint_detector.c \
  -o epd-speex-jni-translator/c/endpoint_detector/endpoint_detector.o

# 2) 링크(dylib 생성)
gcc -dynamiclib -fPIC -o epd-speex-jni-translator/c/speex_encoder/libSpeexEncoderJNI.dylib \
  epd-speex-jni-translator/c/speex_encoder/speex_encoder.o -lstdc++ \
  -L./epd-speex-jni-translator/c/tyche/macOS -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup

gcc -dynamiclib -fPIC -o epd-speex-jni-translator/c/endpoint_detector/libEndpointDetectorJNI.dylib \
  epd-speex-jni-translator/c/endpoint_detector/endpoint_detector.o -lstdc++ \
  -L./epd-speex-jni-translator/c/tyche/macOS -lTycheEpd -lTycheSpeex -lTycheCommon -lTycheWakeup

# 3) os.arch 폴더로 배치 (aarch64/arm64 모두 대비)
mkdir -p epd-speex-jni-translator/c/speex_encoder/aarch64 \
         epd-speex-jni-translator/c/speex_encoder/arm64 \
         epd-speex-jni-translator/c/endpoint_detector/aarch64 \
         epd-speex-jni-translator/c/endpoint_detector/arm64

cp epd-speex-jni-translator/c/speex_encoder/libSpeexEncoderJNI.dylib \
   epd-speex-jni-translator/c/speex_encoder/aarch64/
cp epd-speex-jni-translator/c/speex_encoder/libSpeexEncoderJNI.dylib \
   epd-speex-jni-translator/c/speex_encoder/arm64/

cp epd-speex-jni-translator/c/endpoint_detector/libEndpointDetectorJNI.dylib \
   epd-speex-jni-translator/c/endpoint_detector/aarch64/
cp epd-speex-jni-translator/c/endpoint_detector/libEndpointDetectorJNI.dylib \
   epd-speex-jni-translator/c/endpoint_detector/arm64/
```

### os.arch 주의
- JDK/환경에 따라 `System.getProperty("os.arch")` 값이 `aarch64` 혹은 `arm64`로 다를 수 있습니다.
- 본 예시는 두 폴더에 모두 배치하여 로딩 문제를 피하는 전략입니다.

### 실행 전 점검
- EPD 모델 파일 경로를 실제 환경 경로로 설정하세요.
  - 예: `epd-speex-jni-translator/c/endpoint_detector/skt_epd_model.raw`
- Java 실행 시 `EndpointDetector`/`SpeexEncoder`가 dylib을 정상 로드하는지 확인하세요.