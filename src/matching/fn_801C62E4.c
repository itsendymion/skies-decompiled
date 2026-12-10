extern char lbl_8034BC10;

void fn_8023AB28(const char *path);

#pragma optimize_for_size on
/* Changes the DVD current directory to "/" (fn_8023AB28 = DVDChangeDir). */
void disc_change_to_root(void) {
    fn_8023AB28(&lbl_8034BC10);
}
#pragma optimize_for_size reset
