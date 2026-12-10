extern int fn_80249008(int index);

int fn_80245B78(int value) {
    if (value != 0) {
        goto return_true;
    }

    if (fn_80249008(0) == -1) {
        goto return_false;
    }

    if (fn_80249008(1) != -1) {
        goto return_true;
    }

return_false:
    return 0;

return_true:
    return 1;
}
