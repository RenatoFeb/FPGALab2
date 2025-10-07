#include <iostream>
#include <ap_int.h>
#include <ap_int.h>

void filter(int input[256], int output[256], ap_int<4> c[16]);

int main() {
    const int N = 256;
    int input[N] = {0};
    int output[N] = {0};

    // impulse input at n=0
    input[0] = 1;

    // coefficients
    ap_int<4> coeffs[16] = {1, 2, 0, -3, 0, 4, -5, 0, 1, -2, 0, -3, 0, 4, -5, 0};

    // run the filter
    filter(input, output, coeffs);

    // print first 32 samples (enough to see response)
    std::cout << "FIR Output:" << std::endl;
    for (int i = 0; i < 32; i++) {
        std::cout << "y[" << i << "] = " << output[i] << std::endl;
    }

    return 0;
}