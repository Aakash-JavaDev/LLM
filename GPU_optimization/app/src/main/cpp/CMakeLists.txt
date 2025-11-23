# For more information about using CMake with Android Studio, read the
# documentation: https://d.android.com/studio/projects/add-native-code.html.
# For more examples on how to use CMake, see https://github.com/android/ndk-samples.

# Sets the minimum CMake version required for this project.
cmake_minimum_required(VERSION 3.22.1)
project("gpu_optimize")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# --- Android Toolchain (NDK) ---
if(NOT DEFINED ANDROID_NDK_HOME)
    set(ANDROID_NDK_HOME "/mnt/hdd1/LLM/android/android-sdk/ndk/27.0.12077973")
endif()
set(CMAKE_TOOLCHAIN_FILE "${ANDROID_NDK_HOME}/build/cmake/android.toolchain.cmake")
set(ANDROID_ABI arm64-v8a)
set(ANDROID_PLATFORM android-35)

# --- Vulkan GLSL Compiler ---
set(GLSLC_EXECUTABLE "/mnt/hdd1/LLM/shaderc/glslc/glslc")

# --- Include directories ---
include_directories(
        /mnt/hdd1/LLM/LLM/GPU_optimization/app/src/main/cpp     # JNI code
        /mnt/hdd1/LLM/llama.cpp/ggml/include
        /mnt/hdd1/LLM/llama.cpp/include         # GGML headers
        /mnt/hdd1/LLM/Vulkan-Headers/include         # Vulkan headers
        /mnt/hdd1/LLM/shaderc/include                 # Shaderc headers
)

# --- Prebuilt GGML / Llama shared libraries ---
function(add_prebuilt_so target path)
    add_library(${target} SHARED IMPORTED)
    set_target_properties(${target} PROPERTIES IMPORTED_LOCATION ${path})
endfunction()

add_prebuilt_so(ggml-base   /mnt/hdd1/LLM/llama.cpp/build-android/arm64/bin/libggml-base.so)
add_prebuilt_so(ggml-cpu    /mnt/hdd1/LLM/llama.cpp/build-android/arm64/bin/libggml-cpu.so)
add_prebuilt_so(ggml-vulkan /mnt/hdd1/LLM/llama.cpp/build-android/arm64/bin/libggml-vulkan.so)
add_prebuilt_so(llama       /mnt/hdd1/LLM/llama.cpp/build-android/arm64/bin/libllama.so)
add_prebuilt_so(libmtmd     /mnt/hdd1/LLM/llama.cpp/build-android/arm64/bin/libmtmd.so)

find_library(VULKAN_LIB NAMES vulkan)

# --- Your JNI library ---
add_library(maxtrix_multiplication SHARED /mnt/hdd1/LLM/LLM/GPU_optimization/app/src/main/cpp/maxtrix_multiplication.cpp)

# --- Link libraries ---
target_link_libraries(maxtrix_multiplication PRIVATE ${VULKAN_LIB}
        ggml-base
        ggml-cpu
        ggml-vulkan
        llama
        libmtmd
        android
        log
)

# --- Pass GLSLC path to C++ code as macro ---
add_definitions(-DGLSLC_EXECUTABLE_PATH="${GLSLC_EXECUTABLE}")

# --- Optional: Enable CPU fallback logging macro ---
add_definitions(-DENABLE_CPU_FALLBACK)