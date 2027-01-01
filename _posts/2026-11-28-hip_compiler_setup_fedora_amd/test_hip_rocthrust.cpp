#include <thrust/device_vector.h>
#include <thrust/functional.h>
#include <thrust/host_vector.h>
#include <thrust/reduce.h>
#include <thrust/transform.h>

#include <cstdio>

int main() {
    const thrust::host_vector<int> x{1, 2, 3, 4};
    thrust::device_vector<int> d_x = x;

    thrust::transform(d_x.begin(), d_x.end(), d_x.begin(), d_x.begin(),
                      thrust::multiplies<int>{});
    const int sum = thrust::reduce(d_x.begin(), d_x.end(), 0);

    const bool passed = sum == 30;
    std::printf("%s: sum of squares = %d\n", passed ? "PASS" : "FAIL", sum);
    return passed ? 0 : 1;
}
