typedef signed int s32;

extern s32 lbl_803471D0;

/* Clears lbl_803471D0 (no read of it exists in the retail binary). */
void loader_clear_pending_flag(void) {
    lbl_803471D0 = 0;
}
