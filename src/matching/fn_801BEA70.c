typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern u8 lbl_803473BE;
extern const u8 lbl_8034BAC0[];
extern void shop_screen_create_task(void *owner, s32 first, s32 value, s32 third);

/* Creates the shared menu root in mode 1: records mode (0 when above
 * 0x17) and passes value, replaced by 0 when above 3, to shop_screen_create_task.
 */
void menu_root_create_mode1(void *owner, s32 value, u8 mode) {
    if (mode <= 0x17) {
        lbl_803473BE = mode;
    } else {
        lbl_803473BE = 0;
    }

    /* lbl_8034BAC0 = 4; unsigned compare, negatives also become 0 */
    if (value > *(const u32 *)lbl_8034BAC0 - 1) {
        shop_screen_create_task(owner, 1, 0, 0);
    } else {
        shop_screen_create_task(owner, 1, value, 0);
    }
}
