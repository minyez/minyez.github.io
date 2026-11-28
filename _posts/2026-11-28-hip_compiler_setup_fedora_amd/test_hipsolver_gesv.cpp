#include <hip/hip_runtime.h>
#include <hipsolver/hipsolver.h>

#include <cmath>
#include <cstddef>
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
    // Solve A*x = b with A = [[3, 1], [2, 4]], stored column-major.
    const float a[] = {3, 2, 1, 4};
    const float b[] = {5, 10};
    float x[2]{};
    constexpr int n = 2;
    constexpr int nrhs = 1;

    float *d_a = nullptr, *d_b = nullptr, *d_x = nullptr;
    int *d_pivots = nullptr, *d_info = nullptr;
    CHECK(hipMalloc(&d_a, sizeof(a)));
    CHECK(hipMalloc(&d_b, sizeof(b)));
    CHECK(hipMalloc(&d_x, sizeof(x)));
    CHECK(hipMalloc(&d_pivots, n * sizeof(int)));
    CHECK(hipMalloc(&d_info, sizeof(int)));
    CHECK(hipMemcpy(d_a, a, sizeof(a), hipMemcpyHostToDevice));
    CHECK(hipMemcpy(d_b, b, sizeof(b), hipMemcpyHostToDevice));

    hipsolverHandle_t handle;
    CHECK(hipsolverCreate(&handle));
    std::size_t workspace_bytes = 0;
    CHECK(hipsolverSSgesv_bufferSize(handle, n, nrhs, d_a, n, d_pivots,
                                     d_b, n, d_x, n, &workspace_bytes));
    void* workspace = nullptr;
    if (workspace_bytes != 0) {
        CHECK(hipMalloc(&workspace, workspace_bytes));
    }

    int iterations = 0;
    CHECK(hipsolverSSgesv(handle, n, nrhs, d_a, n, d_pivots, d_b, n, d_x, n,
                         workspace, workspace_bytes, &iterations, d_info));
    int info = 0;
    CHECK(hipMemcpy(&info, d_info, sizeof(info), hipMemcpyDeviceToHost));
    if (info != 0) {
        std::fprintf(stderr, "hipsolverSSgesv reported info = %d\n", info);
        return 1;
    }
    CHECK(hipMemcpy(x, d_x, sizeof(x), hipMemcpyDeviceToHost));
    CHECK(hipsolverDestroy(handle));
    CHECK(hipFree(workspace));
    CHECK(hipFree(d_info));
    CHECK(hipFree(d_pivots));
    CHECK(hipFree(d_x));
    CHECK(hipFree(d_b));
    CHECK(hipFree(d_a));

    const bool passed = std::fabs(x[0] - 1.0f) < 1e-5f
                     && std::fabs(x[1] - 2.0f) < 1e-5f;
    std::printf("%s: x = [%g, %g]\n", passed ? "PASS" : "FAIL", x[0], x[1]);
    return passed ? 0 : 1;
}
