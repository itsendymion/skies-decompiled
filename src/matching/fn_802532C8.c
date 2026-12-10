typedef signed char s8;

int fn_802532C8(s8 *left, s8 *right) {
    s8 left_value;
    s8 right_value;

    for (;;) {
        left_value = left[0];
        right_value = right[0];

        if (left_value < right_value) {
            return 1;
        }
        if (left_value > right_value) {
            return -1;
        }

        left++;
        right++;
        if (*left == 0 || *right == 0) {
            return 0;
        }
    }
}
