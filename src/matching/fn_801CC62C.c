extern int fn_8023A4B0(const char *path);

int file_exists_on_disc(const char *path) {
    return fn_8023A4B0(path) != -1;
}
