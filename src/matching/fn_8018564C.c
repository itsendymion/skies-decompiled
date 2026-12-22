typedef unsigned char u8;
typedef unsigned int u32;

typedef int (*Fn8018564CCallback)(void);

typedef struct FormationScreenRefreshOptionsState {
    u32 flags_00;
    int selected_04;
    u8 pad_08[4];
    u32 available_0C;
    u8 pad_10[0x3C];
    u32 field_4C;
} FormationScreenRefreshOptionsState;

typedef struct FormationScreenRefreshOptionsOwner {
    u8 pad_00[0x24];
    FormationScreenRefreshOptionsState **slot_24;
} FormationScreenRefreshOptionsOwner;

extern Fn8018564CCallback formation_slot_available[5];
extern FormationScreenRefreshOptionsOwner *field_menu_root;
extern u32 formation_mode_changed;
extern void menu_record_set_five_flags(u32 *flags, signed char first, signed char second,
                        signed char third, signed char fourth,
                        signed char fifth);

void formation_screen_refresh_options(void)
{
    int index;
    int first;
    u32 mask;
    u32 bit;
    FormationScreenRefreshOptionsState *state;

    mask = 0;
    first = -1;
    index = 0;
    bit = 1;
    state = field_menu_root->slot_24[0];
    for (index = 0; index < 5; index++) {
        if (formation_slot_available[index]() != 0) {
            mask |= bit << index;
            if (first == -1) {
                first = index;
            }
        }
    }
    state->available_0C = mask;
    if (formation_slot_available[state->selected_04]() == 0) {
        state->selected_04 = first;
    }
    state->field_4C = 0;
    menu_record_set_five_flags(&state->flags_00, 1, 0, 0, 0, 1);
    formation_mode_changed = 0;
}
