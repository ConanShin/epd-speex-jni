#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "com_sktelecom_ap_epdjavawrapper_EndpointDetector.h"
#include "../tyche/linux/amd64/include/libEpdApi.h"


EpdParam convertJavaEpdParamToCpp(JNIEnv *env, jobject jParam) {
    EpdParam cppParam = {0}; // 초기화

    if (env == NULL || jParam == NULL) {
        return cppParam;
    }

    jclass paramClass = (*env)->GetObjectClass(env, jParam);
    if (paramClass == NULL) {
        return cppParam;
    }

    // 필드 ID 획득 및 검증
    jfieldID fidSampleRate = (*env)->GetFieldID(env, paramClass, "sample_rate", "I");
    jfieldID fidMaxSpeechDuration = (*env)->GetFieldID(env, paramClass, "max_speech_duration_secs", "I");
    jfieldID fidTimeOut = (*env)->GetFieldID(env, paramClass, "time_out_secs", "I");
    jfieldID fidPauseLength = (*env)->GetFieldID(env, paramClass, "pause_length_msecs", "I");
    jmethodID midInputType = (*env)->GetMethodID(env, paramClass, "input_type", "()Lcom/sktelecom/ap/epdjavawrapper/EndpointDetector$EpdDataType;");
    jmethodID midOutputType = (*env)->GetMethodID(env, paramClass, "output_type", "()Lcom/sktelecom/ap/epdjavawrapper/EndpointDetector$EpdDataType;");

    if (!fidSampleRate || !fidMaxSpeechDuration || !fidTimeOut || !fidPauseLength || !midInputType || !midOutputType) {
        fprintf(stderr, "Failed to get field IDs\n");
        return cppParam;
    }

    // 정수 필드 추출
    cppParam.sample_rate = (*env)->GetIntField(env, jParam, fidSampleRate);
    cppParam.max_speech_duration_secs = (*env)->GetIntField(env, jParam, fidMaxSpeechDuration);
    cppParam.time_out_secs = (*env)->GetIntField(env, jParam, fidTimeOut);
    cppParam.pause_length_msecs = (*env)->GetIntField(env, jParam, fidPauseLength);

    // EpdDataType enum 필드 추출
    jobject inputTypeObj = (*env)->CallObjectMethod(env, jParam, midInputType);
    jobject outputTypeObj = (*env)->CallObjectMethod(env, jParam, midOutputType);

    if (inputTypeObj == NULL || outputTypeObj == NULL) {
        fprintf(stderr, "Failed to get EpdDataType objects\n");
        return cppParam;
    }

    jclass enumClass = (*env)->FindClass(env, "Lcom/sktelecom/ap/epdjavawrapper/EndpointDetector$EpdDataType;");
    if (enumClass == NULL) {
        fprintf(stderr, "Failed to find EpdDataType class\n");
        return cppParam;
    }

    jmethodID ordinalMethod = (*env)->GetMethodID(env, enumClass, "ordinal", "()I");
    if (ordinalMethod == NULL) {
        fprintf(stderr, "Failed to get ordinal method ID\n");
        return cppParam;
    }

    int inputTypeOrdinal = (*env)->CallIntMethod(env, inputTypeObj, ordinalMethod);
    int outputTypeOrdinal = (*env)->CallIntMethod(env, outputTypeObj, ordinalMethod);

    // Java enum ordinal을 C++ enum 값으로 변환 (switch 문은 그대로 유지)
    // ...

    return cppParam;
}


jobject Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_getEpdStatusEnum(JNIEnv *env, jint status)
{
    jclass enumClass = (*env)->FindClass(env, "com/sktelecom/ap/epdjavawrapper/EndpointDetector$EpdStatus");
    if (enumClass == NULL) {
        return NULL; // Class not found
    }
    jmethodID valueOfMethod = (*env)->GetStaticMethodID(env, enumClass, "valueOf", "(Ljava/lang/String;)Lcom/sktelecom/ap/epdjavawrapper/EndpointDetector$EpdStatus;");
    if (valueOfMethod == NULL) {
        return NULL; // Method not found
    }
    return (*env)->CallStaticObjectMethod(env, enumClass, valueOfMethod, (jint)status);
}

/*
 * Class:     com_sktelecom_ap_epdjavawrapper_EndpointDetector
 * Method:    epd_client_start
 * Signature: ([CLcom/sktelecom/ap/epdjavawrapper/EndpointDetector/EpdParam;)J
 */
JNIEXPORT jlong JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1start
  (JNIEnv *env, jobject object, jstring jModelFile, jobject jParam) {
    if (jModelFile == NULL) {
        // Java에서 예외를 던집니다.
        (*env)->ThrowNew(env, (*env)->FindClass(env, "java/lang/IllegalArgumentException"), "Model file is null");
        return -1;
    }

    const char *model_file = NULL;
    EpdParam param;
    void *epd_handle = NULL;

    // jModelFile이 null이 아닌 경우에만 GetStringUTFChars를 호출합니다.
    model_file = (*env)->GetStringUTFChars(env, jModelFile, NULL);
    if (model_file == NULL) {
        (*env)->ThrowNew(env, (*env)->FindClass(env, "java/lang/OutOfMemoryError"), "Failed to get model file string");
        return -1;
    }
    // Java 객체를 C 구조체로 변환
    param = convertJavaEpdParamToCpp(env, jParam);
    if ((*env)->ExceptionCheck(env)) {
        // 예외가 발생했다면 여기서 처리합니다.
        (*env)->ReleaseStringUTFChars(env, jModelFile, model_file);
        return -1;
    }

    epdClientSetDebugOutput(0);

    struct stat stat_buf;
    if (stat(model_file, &stat_buf) < 0) {
        fprintf(stderr, "errno[%d]: %s (%s)\n", errno, strerror(errno), model_file);
        (*env)->ReleaseStringUTFChars(env, jModelFile, model_file);
        (*env)->ThrowNew(env, (*env)->FindClass(env, "java/io/FileNotFoundException"), "Model file not found");
        return -1;
    }

    epd_handle = epdClientChannelSTART(model_file, param.sample_rate,
                       param.input_type, param.output_type,
                       1, param.max_speech_duration_secs,
                       param.time_out_secs,
                       param.pause_length_msecs);

    (*env)->ReleaseStringUTFChars(env, jModelFile, model_file);

    if (epd_handle == NULL) {
        (*env)->ThrowNew(env, (*env)->FindClass(env, "java/lang/RuntimeException"), "Failed to start EPD client");
        return -1;
    }

    return (jlong)epd_handle;
}

/*
 * Class:     com_sktelecom_ap_epdjavawrapper_EndpointDetector
 * Method:    epd_client_release
 * Signature: (J)I
 */
JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1release
  (JNIEnv *env, jobject obj, jlong handle) {
    void *epd_handle = (void *)handle;
    if (epd_handle == NULL)
        return -1;

    return epdClientChannelRELEASE(epd_handle);
}

/*
 * Class:     com_sktelecom_ap_epdjavawrapper_EndpointDetector
 * Method:    epd_client_run
 * Signature: (J[BI)Lcom/sktelecom/ap/epdjavawrapper/EndpointDetector/EpdStatus;
 */
JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1run
  (JNIEnv *env, jobject obj, jlong handle, jbyteArray data, jint size)
{
    void *epd_handle = (void *)handle;
    if (epd_handle == NULL) {
        return -1;
    }
    jbyte *buffer = (*env)->GetByteArrayElements(env, data, NULL);
    int result = epdClientChannelRUN(epd_handle, (short *)buffer, size, 0);
    (*env)->ReleaseByteArrayElements(env, data, buffer, JNI_ABORT);
    return result;
}
/*
 * Class:     com_sktelecom_ap_epdjavawrapper_EndpointDetector
 * Method:    epd_client_set_log
 * Signature: (Z)V
 */
JNIEXPORT void JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1set_1log
  (JNIEnv *env, jobject obj, jboolean enable) {
  epdClientSetDebugOutput(enable);
}

/*
 * Class:     com_sktelecom_ap_epdjavawrapper_EndpointDetector
 * Method:    epd_client_get_output_size
 * Signature: (J)I
 */
JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1output_1size
  (JNIEnv *env, jobject obj, jlong handle)
{
    void *epd_handle = (void *)handle;
    if (epd_handle == NULL)
        return -1;

    return (jint)epdClientChannelGetOutputDataSize(epd_handle);
}

/*
 * Class:     com_sktelecom_ap_epdjavawrapper_EndpointDetector
 * Method:    epd_client_get_output
 * Signature: (JI)[B
 */
JNIEXPORT jbyteArray JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1output
  (JNIEnv *env, jobject obj, jlong handle, jint buffer_size)
{
    void *epd_handle = (void *)handle;
    if (epd_handle == NULL)
        return NULL;

    // 버퍼 할당
    char *buffer = (char *)malloc(buffer_size * sizeof(char));

    // 데이터 가져오기
    int result = epdClientChannelGetOutputData(epd_handle, buffer, buffer_size);

    if (result < 0) {
        free(buffer);
        return NULL;
    }

    // Java byte 배열 생성
    jbyteArray javaBuffer = (*env)->NewByteArray(env, result);
    if (javaBuffer == NULL) {
        free(buffer);
        return NULL;
    }

    (*env)->SetByteArrayRegion(env, javaBuffer, 0, result, (jbyte*)buffer);
    free(buffer);

    return javaBuffer;
}