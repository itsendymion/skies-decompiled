extern int capture_find_or_setup_texture(int value);

int capture_texture_setup_retry(void) {
    int result;

    if (capture_find_or_setup_texture(1) == 0) {
        result = capture_find_or_setup_texture(1) != 0;
    } else {
        result = 1;
    }
    return result;
}
