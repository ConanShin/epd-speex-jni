#include <jni.h>
#include "../tyche/linux/amd64/include/libSpeexApi.h"
#include "com_sktelecom_ap_epdjavawrapper_SpeexEncoder.h"

JNIEXPORT jlong JNICALL Java_com_sktelecom_ap_epdjavawrapper_SpeexEncoder_getSpeexHandler(
    JNIEnv *env, jobject obj, jint sample_rate) {

    if (sample_rate <= 0) {
        return 0; // Invalid sample rate
    }

    // Create new Speex handler instance
    void *speex_handle = speexSTART(
        (int)sample_rate,
        0, // DATA_LINEAR_PCM16,
        4 // DATA_SPEEX_STREAM
    );

    return (jlong)speex_handle;
}

JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_SpeexEncoder_releaseSpeexHandler(
    JNIEnv *env, jobject obj, jlong handler) {

    void *speex_handle = (void*)handler;
    if (!speex_handle) {
        return -1;
    }

    int result = speexRELEASE(speex_handle);
    return (jint)result;
}

JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_SpeexEncoder_encode(
    JNIEnv *env, jobject obj, jlong handler,
    jbyteArray audio_data, jint size) {

    void *speex_handle = (void*)handler;
    if (!speex_handle || !audio_data || size <= 0) {
        return -1;
    }

    // Get byte array from Java
    jbyte *data = (*env)->GetByteArrayElements(env, audio_data, NULL);
    if (!data) {
        return -1;
    }

    // Process encoding
    int ret = speexRUN(speex_handle, (const myptr)data, (int)size, 0);
    (*env)->ReleaseByteArrayElements(env, audio_data, data, JNI_ABORT);

    if (ret < 0) {
        return -1;
    }

    return (jint)speexGetOutputDataSize(speex_handle);
}

JNIEXPORT jint JNICALL Java_com_sktelecom_ap_epdjavawrapper_SpeexEncoder_getEncodedData(
    JNIEnv *env, jobject obj, jlong handler,
    jbyteArray output_buffer, jint buf_size) {

    void *speex_handle = (void*)handler;
    if (!speex_handle || !output_buffer || buf_size <= 0) {
        return -1;
    }

    // Get output buffer
    jbyte *buffer = (*env)->GetByteArrayElements(env, output_buffer, NULL);
    if (!buffer) {
        return -1;
    }

    // Retrieve encoded data
    speexGetOutputData(speex_handle, (char*)buffer, (int)buf_size);
    (*env)->ReleaseByteArrayElements(env, output_buffer, buffer, 0);

    return 0;
}