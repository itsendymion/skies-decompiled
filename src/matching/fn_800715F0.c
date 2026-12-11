typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattlePhaseCommandEntryState {
    s32 state_00;
    s8 field_04;
    u8 pad_05;
    s16 field_06;
    u8 pad_08[5];
    u8 field_0D;
    u8 field_0E;
    u8 pad_0F;
    u8 pad_10[0x10];
} BattlePhaseCommandEntryState;

typedef struct BattlePhaseCommandEntryEntry {
    u8 pad_00[4];
    u8 field_04;
    u8 pad_05[3];
    s8 field_08;
    u8 pad_09[7];
} BattlePhaseCommandEntryEntry;

typedef struct BattlePhaseCommandEntryRecord {
    u8 pad_00[0x1C];
    u32 flags_1C;
} BattlePhaseCommandEntryRecord;

extern BattlePhaseCommandEntryState battle_command_records[];
extern BattlePhaseCommandEntryEntry battle_slots[];
extern BattlePhaseCommandEntryRecord *battle_members[];
extern s8 game_progress[];
extern s32 battle_selected_slot;
extern s32 battle_turn_slot;
extern s32 current_battle_phase_step;
extern s32 current_battle_phase;

extern void battle_selection_reconcile_and_advance(void);
extern void battle_menu_tasks_finish(void);
extern void battle_command_menu_open(void);

void battle_phase_command_entry(void) {
    s32 index;
    s8 *byte;
    BattlePhaseCommandEntryRecord **record;
    BattlePhaseCommandEntryState *state;
    BattlePhaseCommandEntryEntry *entry;
    u32 flags;

    switch (current_battle_phase_step) {
    case 0:
        index = 0;
        do {
            battle_command_records[index].state_00 = -1;
            battle_command_records[index].field_04 = (u8)index;
            battle_command_records[index].field_06 = -1;
            battle_slots[index].field_04 = (u8)index;
            battle_command_records[index].field_0D = 0;
            battle_command_records[index].field_0E = 0;
            battle_slots[index].field_08 = -1;
            index += 1;
        } while (index < 12);

        battle_turn_slot = 0;
        battle_selected_slot = 0;
        battle_command_menu_open();

        byte = &game_progress[battle_turn_slot];
        record = &battle_members[battle_turn_slot];
        state = &battle_command_records[battle_turn_slot];
        for (;;) {
            if (byte[0x328] == -1) {
                current_battle_phase = 2;
                current_battle_phase_step = 0;
                battle_menu_tasks_finish();
                break;
            }

            flags = (*record)->flags_1C;
            if ((flags & 0x6D00) != 0) {
                if ((flags & 0x800) != 0) {
                    state->state_00 = 3;
                    state->field_04 = -1;
                }

                byte += 1;
                record += 1;
                battle_turn_slot += 1;
                state += 1;
                battle_selected_slot += 1;
            } else {
                current_battle_phase_step = 2;
                break;
            }
        }
        break;

    case 4:
        index = battle_turn_slot;
        if (index > 0) {
            battle_turn_slot = index - 1;
            battle_selected_slot -= 1;
        }
        record = &battle_members[battle_turn_slot];
        for (;;) {
            index = battle_turn_slot;
            if (index < 0) {
                battle_turn_slot = 0;
                battle_selected_slot = 0;
                break;
            }

            if (((*record)->flags_1C & 0x6D00) == 0) {
                break;
            }

            battle_turn_slot = index - 1;
            record -= 1;
            battle_selected_slot -= 1;
        }
        current_battle_phase_step = 1;
        battle_selection_reconcile_and_advance();
        break;

    case 3:
        battle_turn_slot += 1;
        battle_selected_slot += 1;
        current_battle_phase_step = 1;
        /* fall through */

    case 1:
        battle_selection_reconcile_and_advance();
        break;

    case 5:
        current_battle_phase = 2;
        current_battle_phase_step = 0;
        battle_menu_tasks_finish();
        break;
    }
}
