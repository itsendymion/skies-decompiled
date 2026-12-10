typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn80192888State {
    u8 pad_00[0x18];
    s16 first_18[5];
    s16 second_22[3];
} Fn80192888State;

extern u8 game_progress[];
extern void inventory_remove_count(s16 id, s32 mode);

void ship_equipment_remove_from_inventory(void)
{
    Fn80192888State *state =
        (Fn80192888State *)(game_progress + 0x1568);
    s32 i;

    for (i = 0; i < 5; i++) {
        if (state->first_18[i] != -1) {
            inventory_remove_count(state->first_18[i], 1);
        }
    }

    for (i = 0; i < 3; i++) {
        if (state->second_22[i] != -1) {
            inventory_remove_count(state->second_22[i], 1);
        }
    }
}
