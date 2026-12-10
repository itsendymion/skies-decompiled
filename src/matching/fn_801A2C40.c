typedef signed int s32;

extern s32 lbl_80347170[2];
extern s32 lbl_80347178;

void memory_card_reset_poll_state(void) {
    lbl_80347178 = 0;
    lbl_80347170[0] = 1;
    lbl_80347170[0] = 1;
}
