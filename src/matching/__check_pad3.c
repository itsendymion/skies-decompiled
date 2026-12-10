typedef unsigned short u16;

extern void OSResetSystem(int reset, int reset_code, int force_menu);

__declspec(section ".init") void __check_pad3(void)
{
    if ((*(u16 *)0x800030E4 & 0x0EEF) == 0x0EEF) {
        OSResetSystem(0, 0, 0);
    }
}
