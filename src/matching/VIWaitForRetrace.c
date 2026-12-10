typedef unsigned int u32;

__declspec(section ".sdata") extern volatile u32 lbl_80347A64;
__declspec(section ".sdata") extern u32 lbl_80347A6C;

u32 OSDisableInterrupts(void);
void OSRestoreInterrupts(u32 enabled);
void fn_80238268(void *queue);

void fn_8023E460(void)
{
    u32 enabled;
    u32 start_count;

    enabled = OSDisableInterrupts();
    start_count = lbl_80347A64;
    do {
        fn_80238268(&lbl_80347A6C);
    } while (start_count == lbl_80347A64);
    OSRestoreInterrupts(enabled);
}
