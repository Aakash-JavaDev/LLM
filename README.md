# LLM
End to End from LLM Building +  Model Training +  GPU Optimization +  Deployement (Edge Device)

# Building LLMA for Android with SDK Tools +  NDK

NDK Path: mnt/hdd1/LLM/android/android-sdk/ndk/27.0.12077973

sudo apt install android-sdk
sudo apt install android-sdk-platform-tools


mkdir -p build-android && cd build-android

export ANDROID_NDK_HOME="/mnt/hdd1/LLM/android/android-sdk/ndk/27.0.12077973"
export PATH=/mnt/hdd1/LLM/shaderc/glslc:$PATH

Run this from: mnt/hdd1/LLM/llama.cpp/build-android/arm64


cmake -GNinja -S ../../ -B ./ \
  -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake \
  -DANDROID_ABI=arm64-v8a \
  -DANDROID_PLATFORM=android-35 \
  -DGGML_VULKAN=ON \
  -DGGML_CPU_ACCELERATE=ON \
  -DCMAKE_BUILD_TYPE=Release \
  -DGLSLC_EXECUTABLE=/mnt/hdd1/LLM/shaderc/glslc/glslc \
  -DVulkan_INCLUDE_DIR=/mnt/hdd1/LLM/Vulkan-Headers/include \
  -DLLAMA_CURL=OFF


Make this: ninja -j$(( $(nproc) - 1 ))

Once you build this then inside bin folder you will see mnay so and other llama runner files.




