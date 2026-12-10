typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8007181CState {
    s32 state_00;
    s8 field_04;
    char pad_05[0x1B];
} Fn8007181CState;

typedef struct Fn8007181CRecord {
    u8 pad_00[0x1C];
    u32 flags_1C;
} Fn8007181CRecord;

typedef struct Fn8007181CObject {
    u8 pad_00[0x19];
    u8 field_19;
} Fn8007181CObject;

extern Fn8007181CState battle_command_records[];
extern Fn8007181CRecord *battle_members[];
extern s8 game_progress[];
extern Fn8007181CObject *command_ring_task;
extern s32 battle_selected_slot;
extern s32 battle_turn_slot;
extern s32 current_battle_phase_step;
extern s32 current_battle_phase;

extern void battle_menu_tasks_finish(void);

void battle_selection_reconcile_and_advance(void) {
    s8 *byte;
    Fn8007181CRecord **record;
    Fn8007181CState *state;
    u32 flags;

    if (battle_command_records[0].state_00 == 8) {
        battle_turn_slot -= 1;
        current_battle_phase = 2;
        current_battle_phase_step = 0;
        battle_menu_tasks_finish();
        battle_command_records[1].state_00 = 11;
        battle_command_records[2].state_00 = 11;
        battle_command_records[3].state_00 = 11;
        return;
    }

    if (battle_turn_slot < 0) {
        battle_turn_slot = 0;
        battle_selected_slot = 0;
    }

    byte = &game_progress[battle_turn_slot];
    record = &battle_members[battle_turn_slot];
    state = &battle_command_records[battle_turn_slot];

    for (;;) {
        if (battle_turn_slot > 3) {
            battle_turn_slot -= 1;
            current_battle_phase = 2;
            current_battle_phase_step = 0;
            battle_menu_tasks_finish();
            return;
        }

        if (byte[0x328] == -1) {
            battle_turn_slot -= 1;
            current_battle_phase = 2;
            current_battle_phase_step = 0;
            battle_menu_tasks_finish();
            return;
        }

        flags = (*record)->flags_1C;
        if ((flags & 0x6D00) == 0) {
            current_battle_phase_step = 2;
            command_ring_task->field_19 = 1;
            return;
        }

        if ((flags & 0x800) != 0) {
            state->state_00 = 3;
            state->field_04 = -1;
        }

        byte += 1;
        record += 1;
        battle_turn_slot += 1;
        state += 1;
        battle_selected_slot += 1;
    }
}
