/* qsort comparator: ascending by the second int. */
int sort_compare_second_word(int *arg0, int *arg1) {
    return arg0[1] - arg1[1];
}
