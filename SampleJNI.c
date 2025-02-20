#include <stdio.h>
#include "org_example_SampleJNI.h" // 자동 생성된 헤더 파일 포함

/*
 * 클래스:     org_example_SampleJNI
 * 메소드:    hello
 * 서명:      ()V
 */
JNIEXPORT void JNICALL Java_org_example_SampleJNI_hello
  (JNIEnv *env, jobject thisObj) {
    printf("hello conan\n");
    fflush(stdout); // 출력 버퍼 강제 플러시
}