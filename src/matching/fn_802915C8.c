typedef signed int s32;

/* Binomial coefficient C(n, k) as the product (n - k + 1)..n divided by
   k!, with both products accumulated in 32-bit signed integers. */
s32 curve_binomial_coefficient(s32 n, s32 k)
{
    s32 denominator;
    s32 numerator;

    denominator = 1;
    numerator = 1;
    while (k != 0) {
        numerator *= n - k + 1;
        denominator *= k;
        k--;
    }
    return numerator / denominator;
}
