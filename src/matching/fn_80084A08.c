typedef signed short s16;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandItemsStatus {
    s32 state_00;
    s8 value_04;
    char pad_05;
    s16 kind_06;
    char pad_08[6];
    u8 flag_0E;
    char pad_0F[0x11];
} BattleCommandItemsStatus;

typedef struct BattleCommandItemsData {
    s16 index_00;
    char pad_02[2];
    u32 flags_04;
} BattleCommandItemsData;

typedef struct BattleCommandItemsObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
    char pad_1A[0x0A];
    BattleCommandItemsData *data_24;
} BattleCommandItemsObject;

typedef struct BattleCommandItemsCallback {
    void (*callback_00)(void);
    char pad_04[0x15];
    u8 state_19;
} BattleCommandItemsCallback;

typedef struct BattleCommandItemsRuntime {
    char pad_00[4];
    s8 value_04;
    char pad_05;
    s16 kind_06;
    char pad_08[8];
} BattleCommandItemsRuntime;

typedef struct BattleCommandItemsEntry {
    char pad_00[0x13];
    u8 mode_13;
    s8 chance_14;
    char pad_15[0xF];
} BattleCommandItemsEntry;

extern BattleCommandItemsStatus battle_command_records[];
extern BattleCommandItemsRuntime battle_slots[];
extern BattleCommandItemsCallback *battle_piece_tasks[];
extern BattleCommandItemsEntry item_records[];
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_slot_state_change(s16 index, int mode);
extern s32 battle_slot_resolve_command_against_target(s32 arg0, s32 index);
extern int game_rand(void);
extern void battle_id_table_release(s16 kind);
extern int battle_resources_ready(void);
extern void battle_slot_update_low_value_flag(s16 index);
extern void battle_piece_task_idle_forward(void);

void battle_command_items(BattleCommandItemsObject *object) {
    int target;
    s16 index;
    int kind;
    int value;
    BattleCommandItemsData *data;
    u8 state;

    data = object->data_24;
    index = data->index_00;
    value = battle_command_records[index].value_04;
    kind = battle_command_records[index].kind_06 - 0xF0;
    state = object->state_19;

    switch (state) {
    case 0:
        if (battle_slot_readiness_filter(index, 0x16) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 1;
            if (kind != -1) {
                BattleCommandItemsEntry *entry = &item_records[kind];

                battle_command_records[index].flag_0E = 0;
                if (entry->chance_14 > game_rand() % 100) {
                    battle_id_table_release(kind + 0xF0);
                    battle_command_records[index].flag_0E = 1;
                    if (entry->chance_14 == 100) {
                        battle_command_records[index].flag_0E = 0;
                    }
                }
            }
        }
        break;

    case 1:
        target = index;
        if (battle_slot_readiness_filter(index, 0) != 0 &&
            battle_slot_resolve_command_against_target(target, value) != 0) {
            battle_slot_state_change(index, 0xD);
            battle_slots[index].value_04 = value;
            battle_slots[index].kind_06 = kind;
            object->state_19 = 0xB;
        }
        break;

    case 0xB:
        if (battle_slot_readiness_filter(index, 0xD) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 0xD;
        }
        break;

    case 0xD:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            BattleCommandItemsEntry *entry = &item_records[kind];

            if ((index != value && entry->mode_13 != 2) ||
                battle_resources_ready() == 1) {
                battle_slot_update_low_value_flag(index);
                battle_slot_pick_idle_state(index, 0);
                object->state_19 = 0xC;
            }
        }
        break;

    case 0xC:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            data->flags_04 |= 1;
            battle_piece_tasks[index]->callback_00 = battle_piece_task_idle_forward;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;

    default:
        break;
    }
}
