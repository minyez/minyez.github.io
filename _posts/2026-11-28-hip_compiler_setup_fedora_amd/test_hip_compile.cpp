#include <hip/hip_runtime.h>
#include <cstdio>
#include <cstdlib>

void check(hipError_t status, const char* step) {
    if (status != hipSuccess) {
        std::fprintf(stderr, "%s: %s\n", step, hipGetErrorString(status));
        std::exit(EXIT_FAILURE);
    }
}

__global__ void write_value(int* output) {
    *output = 42;
}

int main() {
    hipDeviceProp_t gpu{};
    check(hipGetDeviceProperties(&gpu, 0), "Detect GPU");

    int* device_value = nullptr;
    check(hipMalloc(&device_value, sizeof(int)), "Allocate GPU memory");

    write_value<<<1, 1>>>(device_value);
    check(hipGetLastError(), "Launch kernel");
    check(hipDeviceSynchronize(), "Run kernel");

    int result = 0;
    check(hipMemcpy(&result, device_value, sizeof(result), hipMemcpyDeviceToHost),
          "Copy result to CPU");
    check(hipFree(device_value), "Free GPU memory");

    std::printf("%s on %s (%s): got %d, expected 42\n",
                result == 42 ? "PASS" : "FAIL", gpu.name, gpu.gcnArchName, result);
    return result == 42 ? EXIT_SUCCESS : EXIT_FAILURE;
}
