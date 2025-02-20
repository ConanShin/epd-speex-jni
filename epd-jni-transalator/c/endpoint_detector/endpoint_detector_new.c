#include <jni.h>
#include <stdlib.h>
#include <string.h>
#include "com_sktelecom_ap_epdjavawrapper_EndpointDetector.h"
#include "endpoint_detector.h"

// Java ↔ C 타입 변환 핸들러
static EpdParam convert_java_param(JNIEnv *env, jobject jparam) {
    jclass paramClass = env->GetObjectClass(jparam);

    EpdParam param = {
        .sample_rate = env->GetIntField(jparam,
                          env->GetFieldID(paramClass, "sample_rate", "I")),
        .max_speech_duration_secs = env->GetIntField(jparam,
                              env->GetFieldID(paramClass, "max_speech_duration_secs", "I")),
        .time_out_secs = env->GetIntField(jparam,
                           env->GetFieldID(paramClass, "time_out_secs", "I")),
        .pause_length_msecs = env->GetIntField(jparam,
                             env->GetFieldID(paramClass, "pause_length_msecs", "I")),
        .input_type = (epd_data_type)env->GetIntField(jparam,
                           env->GetFieldID(paramClass, "input_type", "I")),
        .output_type = (epd_data_type)env->GetIntField(jparam,
                            env->GetFieldID(paramClass, "output_type", "I"))
    };
    return param;
}

JNIEXPORT jlong JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1start(
    JNIEnv *env, jobject obj, jstring jmodel_file, jobject jparam) {

    const char *model_file = env->GetStringUTFChars(jmodel_file, 0);
    EpdParam param = convert_java_param(env, jparam);

    long handle = epd_client_start(model_file, param);

    env->ReleaseStringUTFChars(jmodel_file, model_file);
    return handle;
}

JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1release(
    JNIEnv *env, jobject obj, jlong handle) {
    return epd_client_release(handle);
}

JNIEXPORT jobject JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1run(
    JNIEnv *env, jobject obj, jlong handle, jbyteArray jdata, jint jsize) {

    jbyte *data = env->GetByteArrayElements(jdata, 0);
    EpdStatus status = epd_client_run(handle, (char *)data, jsize);
    env->ReleaseByteArrayElements(jdata, data, 0);

    // EpdStatus enum 매핑
    jclass statusClass = env->FindClass("com/sktelecom/ap/epdjavawrapper/EndpointDetector$EpdStatus");
    jmethodID valueOf = env->GetStaticMethodID(statusClass, "valueOf", "(I)Lcom/sktelecom/ap/epdjavawrapper/EndpointDetector$EpdStatus;");
    return env->CallStaticObjectMethod(statusClass, valueOf, (jint)status);
}

JNIEXPORT void JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1set_1log(
    JNIEnv *env, jobject obj, jboolean enable) {
    epd_client_set_log(enable ? 1 : 0);
}

JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1output_1size(
    JNIEnv *env, jobject obj, jlong handle) {
    return epd_client_get_output_size(handle);
}

JNIEXPORT jbyteArray JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1output(
    JNIEnv *env, jobject obj, jlong handle, jint jbuffer_size) {

    int buffer_size = (int)jbuffer_size;
    char *buffer = (char *)malloc(buffer_size);
    int ret = epd_client_get_output(handle, buffer, buffer_size);

    jbyteArray result = env->NewByteArray(ret);
    env->SetByteArrayRegion(result, 0, ret, (jbyte *)buffer);
    free(buffer);

    return result;
}

JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1msec_1start_1detect(
    JNIEnv *env, jobject obj, jlong handle) {
    return epd_client_get_msec_start_detect(handle);
}

JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1msec_1end_1detect(
    JNIEnv *env, jobject obj, jlong handle) {
    return epd_client_get_msec_end_detect(handle);
}

JNIEXPORT jintArray JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1get_1speech_1boundary(
    JNIEnv *env, jobject obj, jlong handle) {

    int times[2];
    int ret = epd_client_get_speech_boundary(handle, &times[0], &times[1]);

    jintArray result = env->NewIntArray(2);
    env->SetIntArrayRegion(result, 0, 2, (jint *)times);
    return result;
}

JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_EndpointDetector_epd_1client_1save_1speech_1data(
    JNIEnv *env, jobject obj, jlong handle, jstring jpath, jstring jfile) {

    const char *path = env->GetStringUTFChars(jpath, 0);
    const char *file = env->GetStringUTFChars(jfile, 0);

    int ret = epd_client_save_speech_data(handle, path, file);

    env->ReleaseStringUTFChars(jpath, path);
    env->ReleaseStringUTFChars(jfile, file);
    return ret;
}
