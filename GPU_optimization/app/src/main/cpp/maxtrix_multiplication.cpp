//
// Created by mahak-garg on 11/23/25.
//

#include "maxtrix_multiplication.h"
#include <vulkan/vulkan.h>
#include <ggml-cpu.h>

extern "C"
JNIEXPORT void JNICALL
Java_com_example_gpu_1optimize_MainActivity_runMatrixTest(JNIEnv *env, jobject thiz) {

LOGI("Starting 4-D Matrix Multiplication Test with backend check...");

bool useVulkan = false;

// --- Vulkan / Mali GPU detection ---
VkInstance instance;
VkApplicationInfo appInfo = {};
appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
appInfo.pApplicationName = "LLMTest";
appInfo.applicationVersion = VK_MAKE_VERSION(1,0,0);
appInfo.pEngineName = "No Engine";
appInfo.engineVersion = VK_MAKE_VERSION(1,0,0);
appInfo.apiVersion = VK_API_VERSION_1_2;

VkInstanceCreateInfo createInfo = {};
createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
createInfo.pApplicationInfo = &appInfo;

if (vkCreateInstance(&createInfo, nullptr, &instance) == VK_SUCCESS) {
LOGI("Vulkan available: Mali GPU (if present) can be used");
useVulkan = true;
vkDestroyInstance(instance, nullptr);
}
else {
LOGI("Vulkan not available, falling back to CPU backend");
}

// --- Initialize GGML context ---
struct ggml_init_params params = {};
params.mem_size = 32 * 1024 * 1024; // 64 MB
params.mem_buffer = malloc(params.mem_size);

if (!params.mem_buffer) {
    LOGI("Failed to allocate memory for GGML");
    return;
}

ggml_context* ctx = ggml_init(params);

// --- Create 4-D tensors ---
const int N = 2;
const int C = 8;
const int H = 16;
const int W = 16;

ggml_tensor* A = ggml_new_tensor_4d(ctx, GGML_TYPE_F32, N, C, H, W);
ggml_tensor* B = ggml_new_tensor_4d(ctx, GGML_TYPE_F32, N, C, H, W);

// Fill tensors
float* dataA = (float*)A->data;
float* dataB = (float*)B->data;
int total = N*C*H*W;
for (int i=0; i<total; i++) {
dataA[i] = i*0.001f;
dataB[i] = i*0.002f;
}

auto start = std::chrono::high_resolution_clock::now();

ggml_tensor* C_tensor = nullptr;

if (useVulkan) {
// Vulkan backend multiplication
LOGI("Using Vulkan backend for multiplication");
C_tensor = ggml_mul(ctx, A, B); // GGML automatically dispatches to Vulkan if compiled
} else {
// CPU backend multiplication
LOGI("Using CPU backend for multiplication");
C_tensor = ggml_mul(ctx, A, B);
}


struct ggml_cgraph* graph = ggml_new_graph(ctx);
ggml_build_forward_expand(graph, C_tensor);
struct ggml_cplan cplan = ggml_graph_plan(graph, GGML_DEFAULT_N_THREADS, NULL);
ggml_graph_compute(graph, &cplan,4);
auto end = std::chrono::high_resolution_clock::now();
double ms = std::chrono::duration<double, std::milli>(end-start).count();

LOGI("4-D Matrix multiplication done in %.2f ms", ms);

ggml_free(ctx);
free(params.mem_buffer);
}