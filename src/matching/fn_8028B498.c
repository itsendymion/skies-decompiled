typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8028B498Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8028B498Vector;

typedef struct Fn8028B498Entry {
    s32 flag_00;
    u8 pad_04[0x04];
    s32 flag_08;
    s32 bits_0C;
    s32 state_10;
    s32 mode_14;
    Fn8028B498Vector position_18;
    u8 pad_24[0x0C];
    Fn8028B498Vector direction_30;
    u8 pad_3C[0x24];
} Fn8028B498Entry;

typedef struct Fn8028B498State {
    Fn8028B498Entry entries[8];
    u8 pad_300[0x0C];
    s32 active_30C;
    s32 field_310;
    s32 field_314;
    s32 pending_318;
    s32 field_31C;
    s32 field_320;
} Fn8028B498State;

extern Fn8028B498State light_bank2;
extern void *matrix_stack_top;

extern void fn_802390B4(void *context, Fn8028B498Vector *position, Fn8028B498Vector *direction);

void light_bank2_to_view_space(void)
{
    Fn8028B498Entry *entry;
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
