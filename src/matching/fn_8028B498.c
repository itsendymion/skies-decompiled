typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct LightBank2ToViewSpaceVector {
    f32 x;
    f32 y;
    f32 z;
} LightBank2ToViewSpaceVector;

typedef struct LightBank2ToViewSpaceEntry {
    s32 flag_00;
    u8 pad_04[0x04];
    s32 flag_08;
    s32 bits_0C;
    s32 state_10;
    s32 mode_14;
    LightBank2ToViewSpaceVector position_18;
    u8 pad_24[0x0C];
    LightBank2ToViewSpaceVector direction_30;
    u8 pad_3C[0x24];
} LightBank2ToViewSpaceEntry;

typedef struct LightBank2ToViewSpaceState {
    LightBank2ToViewSpaceEntry entries[8];
    u8 pad_300[0x0C];
    s32 active_30C;
    s32 field_310;
    s32 field_314;
    s32 pending_318;
    s32 field_31C;
    s32 field_320;
} LightBank2ToViewSpaceState;

extern LightBank2ToViewSpaceState light_bank2;
extern void *matrix_stack_top;

extern void fn_802390B4(void *context, LightBank2ToViewSpaceVector *position, LightBank2ToViewSpaceVector *direction);

void light_bank2_to_view_space(void)
{
    LightBank2ToViewSpaceEntry *entry;
    s32 *active;
    s32 i;

    light_bank2.active_30C = 0;
    light_bank2.pending_318 = 0;
    for (i = 0; i < 8; i++) {
        active = &light_bank2.active_30C;
        entry = &light_bank2.entries[i];
        if (entry->state_10 == 1) {
            fn_802390B4(matrix_stack_top, &entry->position_18, &entry->direction_30);
            switch (entry->mode_14) {
            case 0:
            case 3:
                *active |= entry->bits_0C;
                light_bank2.pending_318 |= entry->bits_0C;
                break;
            }
        }
    }
    if (*active != 0) {
        light_bank2.field_310 = 2;
        light_bank2.field_314 = 1;
        light_bank2.field_31C = 2;
        light_bank2.field_320 = 1;
    }
    light_bank2.entries[0].flag_08 = 1;
    light_bank2.entries[0].flag_00 = 1;
}
