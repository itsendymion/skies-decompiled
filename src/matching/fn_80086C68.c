typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattlePartyCommandDispatchRecord {
    char pad_00[0x1C];
    u32 flags;
} BattlePartyCommandDispatchRecord;

typedef struct BattlePartyCommandDispatchData {
    s16 index;
    char pad_02[2];
    u32 flags;
    BattlePartyCommandDispatchRecord* record;
} BattlePartyCommandDispatchData;

typedef struct BattlePartyCommandDispatchObject BattlePartyCommandDispatchObject;

struct BattlePartyCommandDispatchObject {
    void (*callback)(BattlePartyCommandDispatchObject*);
    char pad_04[0x15];
    u8 state;
    char pad_1A[0xA];
    BattlePartyCommandDispatchData* data;
};

typedef struct BattlePartyCommandDispatchState {
    int state;
    s8 value;
    char pad_05;
    s16 timer;
    char pad_08[0x18];
} BattlePartyCommandDispatchState;

extern BattlePartyCommandDispatchState battle_command_records[];
extern BattlePartyCommandDispatchObject* battle_piece_tasks[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern int battle_piece_touches(s16 index, int value);
extern void battle_party_slot_choose_target(s16 index);
extern int battle_party_slot_target_for_command(s16 index);

extern void battle_command_items(BattlePartyCommandDispatchObject* object);
extern void battle_command_vyse_special_first(BattlePartyCommandDispatchObject* object);
extern void battle_command_vyse_special_second(BattlePartyCommandDispatchObject* object);
extern void battle_command_magic_and_smove(BattlePartyCommandDispatchObject* object);
extern void battle_command_run(BattlePartyCommandDispatchObject* object);
extern void battle_command_focus(BattlePartyCommandDispatchObject* object);
extern void battle_command_guard(BattlePartyCommandDispatchObject* object);
extern void battle_slot_task_targeted_interaction(BattlePartyCommandDispatchObject* object);
extern void battle_command_weapon_attack(BattlePartyCommandDispatchObject* object);

/* Party turn start callback (installed by battle_phase_start_acting_slot for slots < 4).
   It resolves the slot's command, then hands battle_piece_tasks[index] to the
   phase handler for the command kind and resets its state byte (+0x19). */
void battle_party_command_dispatch(BattlePartyCommandDispatchObject* object) {
    s16 index;
    BattlePartyCommandDispatchData* data;
    BattlePartyCommandDispatchRecord* record;
    int state;

    data = object->data;
    record = data->record;
    index = data->index;

    switch (object->state) {
    case 0:
        /* Record flags 0x6500: set data flag 2 and stay in state 0. */
        if (record->flags & 0x6500) {
            data->flags |= 2;
            break;
        }

        /* Flag 0x800 or no target (-1): fall back to kind 3 via battle_party_slot_choose_target. */
        if ((record->flags & 0x800) != 0 || battle_command_records[index].value == -1) {
            battle_command_records[index].state = 3;
            battle_command_records[index].timer = 0;
            battle_party_slot_choose_target(index);
        } else if (battle_command_records[index].state == 11) {
            data->flags |= 2;
        }

        object->state = 3;
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 0x16) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state = 2;
        }
        break;

    case 2:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            object->state = 3;
        }
        break;

    case 3:
        state = battle_command_records[index].state;
        if (state != 4 && state != 6 && state != 0) {
            if (state == 3 && battle_command_records[index].timer == 0) {
                battle_party_slot_choose_target(index);
            }

            state = battle_command_records[index].state;
            /* battle_party_slot_target_for_command runs unless kind 3 has timer != 1; the timer resets
               only for kind 3 with timer 1 and the target in contact (battle_piece_touches). */
            if ((state != 3 || battle_command_records[index].timer == 1) &&
                battle_party_slot_target_for_command(index) != 0 && state == 3 &&
                battle_piece_touches(index, battle_command_records[index].value) != 0) {
                battle_command_records[index].timer = 0;
            }
        }

        data->flags |= 1;

        switch (battle_command_records[index].state) {
        case 0:
            battle_piece_tasks[index]->callback = battle_command_focus;
            battle_piece_tasks[index]->state = 0;
            break;

        case 6:
            battle_piece_tasks[index]->callback = battle_command_run;
            battle_piece_tasks[index]->state = 0;
            break;

        case 4:
            battle_piece_tasks[index]->callback = battle_command_guard;
            battle_piece_tasks[index]->state = 0;
            break;

        case 3:
            if (battle_command_records[index].timer == 0) {
                battle_piece_tasks[index]->callback = battle_command_weapon_attack;
                battle_piece_tasks[index]->state = 0;
                battle_command_weapon_attack(object);
            } else {
                battle_piece_tasks[index]->callback = battle_slot_task_targeted_interaction;
                battle_piece_tasks[index]->state = 0;
            }
            break;

        case 1:
        case 2:
            battle_piece_tasks[index]->callback = battle_command_magic_and_smove;
            battle_piece_tasks[index]->state = 0;
            break;

        case 8:
            /* Kind 8 id 0x3D takes its own handler. */
            if (battle_command_records[index].timer == 0x3D) {
                battle_piece_tasks[index]->callback = battle_command_vyse_special_second;
                battle_piece_tasks[index]->state = 0;
            } else {
                battle_piece_tasks[index]->callback = battle_command_vyse_special_first;
                battle_piece_tasks[index]->state = 0;
            }
            break;

        case 5:
            battle_piece_tasks[index]->callback = battle_command_items;
            battle_piece_tasks[index]->state = 0;
            break;
        }
        break;
    }
}
