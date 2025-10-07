#include <ap_int.h>


void filter(int input[256], int output[256], ap_int<4> c[16]) {

    #pragma HLS INTERFACE ap_memory port=input
    #pragma HLS INTERFACE ap_memory port=output
    #pragma HLS INTERFACE s_axilite port=c bundle=CTRL
    #pragma HLS INTERFACE s_axilite port=return bundle=CTRL


    static int shift_reg[16] = {0};

    loop: for (int n = 0; n < 256; n++) { // for every input element
        int acc = 0;

        // move every index in shift reg +1 index 
        for (int i = 15; i > 0; i--) {
            shift_reg[i] = shift_reg[i-1]; // oldest in filter deleted
        }
        shift_reg[0] = input[n];   // set shift_reg [0] to our newest input
        // sum 
        for (int i = 0; i < 16; i++) {
            acc += shift_reg[i] * c[i]; // multiply every element by its respective coefficient
        }

        output[n] = acc; // take the sum of responses for instantious response

    }
}

