#include <hip/hip_runtime.h>
#include <hipblas/hipblas.h>

#include <cstdio>

#define CHECK(call)                                                       \
    do {                                                                  \
        const int status = static_cast<int>(call);                        \
        if (status != 0) {                                                \
            std::fprintf(stderr, "%s failed (status %d)\n", #call, status); \
            return 1;                                                     \
        }                                                                 \
    } while (false)

int main() {
    // Column-major storage for A = [[1, 2], [3, 4]] and B = [[5, 6], [7, 8]].
    const float a[] = {1, 3, 2, 4};
    const float b[] = {5, 7, 6, 8};
    float c[4]{};
    constexpr int n = 2;
    const float alpha = 1.0f;
    const float beta = 0.0f;

    float *d_a = nullptr, *d_b = nullptr, *d_c = nullptr;
    CHECK(hipMalloc(&d_a, sizeof(a)));
    CHECK(hipMalloc(&d_b, sizeof(b)));
    CHECK(hipMalloc(&d_c, sizeof(c)));
    CHECK(hipMemcpy(d_a, a, sizeof(a), hipMemcpyHostToDevice));
    CHECK(hipMemcpy(d_b, b, sizeof(b), hipMemcpyHostToDevice));

    hipblasHandle_t handle;
    CHECK(hipblasCreate(&handle));
    CHECK(hipblasSgemm(handle, HIPBLAS_OP_N, HIPBLAS_OP_N, n, n, n,
                       &alpha, d_a, n, d_b, n, &beta, d_c, n));
    CHECK(hipMemcpy(c, d_c, sizeof(c), hipMemcpyDeviceToHost));
    CHECK(hipblasDestroy(handle));
    CHECK(hipFree(d_c));
    CHECK(hipFree(d_b));
    CHECK(hipFree(d_a));

    const bool passed = c[0] == 19 && c[1] == 43 && c[2] == 22 && c[3] == 50;
    std::printf("%s: C = [[%g, %g], [%g, %g]]\n",
                passed ? "PASS" : "FAIL", c[0], c[2], c[1], c[3]);
    return passed ? 0 : 1;
}
