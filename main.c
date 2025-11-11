#include <stdio.h>
#include <stdint.h>
#include <math.h>

uint32_t fadd(uint32_t a, uint32_t b)
{
    // Extract sign, exponent, mantissa
    uint32_t sign_a = (a >> 31) & 0x1;
    uint32_t exp_a = (a >> 23) & 0xFF;
    uint32_t mant_a = a & 0x7FFFFF;

    uint32_t sign_b = (b >> 31) & 0x1;
    uint32_t exp_b = (b >> 23) & 0xFF;
    uint32_t mant_b = b & 0x7FFFFF;

    // Add implicit 1 for normalized numbers
    mant_a |= 1 << 23;
    mant_b |= 1 << 23;

    // Align exponents
    if (exp_a > exp_b) {
        mant_b >>= (exp_a - exp_b);
        exp_b = exp_a;
    } else if (exp_b > exp_a) {
        mant_a >>= (exp_b - exp_a);
        exp_a = exp_b;
    }

    // Add mantissas (signs are same => both positive)
    uint32_t mant_res = mant_a + mant_b;
    uint32_t exp_res = exp_a;

    // Normalize if overflow in mantissa
    if (mant_res & (1 << 24)) {
        mant_res >>= 1;
        exp_res += 1;
    }

    // Remove implicit 1
    mant_res &= 0x7FFFFF;

    // Combine back
    uint32_t result = (sign_a << 31) | (exp_res << 23) | mant_res;
    return result;
}

int main(void)
{
    union {
        float f;
        uint32_t u;
    } A, B, C, Expected;

    A.f = 25.0f;
    B.f = 0.1f;

    C.u = fadd(A.u, B.u);

    Expected.f = 25.1f;

    printf("A = %f (0x%08X)\n", A.f, A.u);
    printf("B = %f (0x%08X)\n", B.f, B.u);
    printf("Result = %f (0x%08X)\n", C.f, C.u);
    printf("Expected = %f (0x%08X)\n", Expected.f, Expected.u);
    printf("Truncation Error = %.10f\n", fabsf(C.f - Expected.f));

    return 0;
}
