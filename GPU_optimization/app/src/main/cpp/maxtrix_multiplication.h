//
// Created by mahak-garg on 11/23/25.
//

#ifndef GPU_OPTIMIZE_MAXTRIX_MULTIPLICATION_H
#define GPU_OPTIMIZE_MAXTRIX_MULTIPLICATION_H


#include <jni.h>
#include <android/log.h>
#include <chrono>

// GGML includes
#include "ggml.h"
#include "ggml-vulkan.h"

// Logging macros
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "LLMTest", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "LLMTest", __VA_ARGS__)

// JNI function declarations
extern "C" JNIEXPORT void JNICALL
Java_com_example_llmtestapp_MainActivity_runMatrixTest(JNIEnv* env, jobject thiz);

#endif