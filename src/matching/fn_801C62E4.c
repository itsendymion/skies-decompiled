extern char disc_root_path;

void fn_8023AB28(const char *path);

#pragma optimize_for_size on
/* Changes the DVD current directory to "/" (fn_8023AB28 = DVDChangeDir). */
void disc_change_to_root(void) {
    fn_8023AB28(&disc_root_path);
}
#pragma optimize_for_size reset
