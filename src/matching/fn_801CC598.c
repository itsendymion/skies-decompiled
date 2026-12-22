extern char disc_saved_directory;
extern int fn_8023AB28(const char* path);

int disc_change_to_saved_directory(void) {
    return fn_8023AB28(&disc_saved_directory);
}
