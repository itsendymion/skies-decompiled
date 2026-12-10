typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

typedef struct SramControlBlock {
    u8 data_00[0x40];
    u32 offset_40;
    s32 interrupts_enabled_44;
    s32 locked_48;
    s32 sync_4C;
} SramControlBlock;

extern SramControlBlock Scb_80317580;
extern s32 fn_80236BA0(void *buffer, u32 offset, u32 size);

void fn_80236B40(s32 channel, void *context)
{
    SramControlBlock *control = &Scb_80317580;
    u32 *offset = &control->offset_40;

    control->sync_4C = fn_80236BA0(
        &control->data_00[*offset],
        *offset,
        0x40 - *offset);
    if (control->sync_4C != 0) {
        *offset = 0x40;
    }
}
