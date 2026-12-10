extern char lbl_8034686C[4];
extern void OSReport(const char *format, ...);

void OSRegisterVersion(const char *version) {
    OSReport(lbl_8034686C, version);
}
