extern void fn_8024DF5C(unsigned int value);
extern void fn_80252D78(void);
extern void fn_8024DA8C(void);
extern void fn_80250850(void);

/*
 * Frame-start GX calls from the main loop: draw-sync token 0xFEEB
 * (fn_8024DF5C follows the GXSetDrawSync pattern), then three helpers.
 */
void video_start_frame(void) {
    fn_8024DF5C(0xFEEB);
    fn_80252D78();
    fn_8024DA8C();
    fn_80250850();
}
