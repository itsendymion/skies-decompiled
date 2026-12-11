typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandMagicAndSmoveStatus {
    s32 state_00;
    s8 value_04;
    char pad_05[1];
    s16 timer_06;
    char pad_08[5];
    u8 byte_0D;
    char pad_0E[0x12];
} BattleCommandMagicAndSmoveStatus;

typedef struct BattleCommandMagicAndSmoveRecord {
    char pad_00[0x10];
    u32 flags_10;
    char pad_14[8];
    u32 flags_1C;
    char pad_20[0xDE];
    u8 byte_FE;
} BattleCommandMagicAndSmoveRecord;

typedef struct BattleCommandMagicAndSmoveData {
    s16 index_00;
    char pad_02[2];
    u32 flags_04;
    char pad_08[0x34];
    s32 value_3C;
} BattleCommandMagicAndSmoveData;

typedef struct BattleCommandMagicAndSmoveObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
    char pad_1A[0x0A];
    BattleCommandMagicAndSmoveData* data_24;
} BattleCommandMagicAndSmoveObject;

typedef struct BattleCommandMagicAndSmoveCallback {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
} BattleCommandMagicAndSmoveCallback;

typedef struct BattleCommandMagicAndSmoveRuntime {
    char pad_00[4];
    s8 value_04;
    char pad_05;
    s16 timer_06;
    char pad_08[8];
} BattleCommandMagicAndSmoveRuntime;

typedef struct BattleCommandMagicAndSmoveTable {
    char pad_00[0x15];
    s8 value_15;
    u8 value_16;
    char pad_17;
    s8 flag_18;
    char pad_19[0x17];
} BattleCommandMagicAndSmoveTable;

extern BattleCommandMagicAndSmoveStatus battle_command_records[];
extern BattleCommandMagicAndSmoveRecord* battle_members[];
extern BattleCommandMagicAndSmoveCallback* battle_piece_tasks[];
extern BattleCommandMagicAndSmoveRuntime battle_slots[];
extern const BattleCommandMagicAndSmoveTable magic_records[];

extern int battle_slot_readiness_filter(int index, int mode);
extern void battle_slot_pick_idle_state(s16 index, s32 mode);
extern void battle_slot_state_change(int index, int mode);
extern s32 battle_slot_resolve_command_against_target(s32 arg0, s32 index);
extern void battle_effect_apply_to_slot(s16 index, s16 arg1, s16 arg2);
extern s32 battle_resources_ready(void);
extern void battle_slot_update_low_value_flag(s16 index);
extern void battle_party_slot_pick_item(s16 slot);
extern void battle_piece_task_idle_forward(void);

void battle_command_magic_and_smove(BattleCommandMagicAndSmoveObject* object) {
    s16 index;
    int value;
    BattleCommandMagicAndSmoveData* data;

    data = object->data_24;
    index = data->index_00;
    value = battle_command_records[index].value_04;

    switch (object->state_19) {
    case 0:
        if (battle_slot_readiness_filter(index, 0x16) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 1;
            if (battle_command_records[index].timer_06 == 0x77) {
                battle_party_slot_pick_item(index);
                battle_command_records[index].byte_0D = 0;
            }
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 0) != 0 &&
            battle_slot_resolve_command_against_target(index, value) != 0) {
            const BattleCommandMagicAndSmoveTable* table;
            s16 previous;

            table = &magic_records[(u8)battle_command_records[index].timer_06];
            previous = data->value_3C;
            data->value_3C = (s8)battle_command_records[index].byte_0D;
            battle_command_records[index].byte_0D = 0;
            battle_effect_apply_to_slot(index, 0, 100);
            data->value_3C = previous;

            if (table->flag_18 == 0) {
                switch (table->value_15) {
                case 0:
                case 4:
                case 0x11:
                    if ((battle_members[index]->flags_10 & 0x10) != 0) {
                        battle_members[index]->flags_10 |= 0x20;
                    } else {
                        battle_members[index]->flags_10 |= 0x10;
                    }
                    break;

                case 0x1F:
                case 0x20:
                    if ((battle_members[index]->flags_10 & 4) != 0) {
                        battle_members[index]->flags_10 |= 8;
                    } else {
                        battle_members[index]->flags_10 |= 4;
                    }
                    break;

                case 0x12:
                case 0x13:
                case 0x14:
                case 0x15:
                case 0x16:
                    if ((battle_members[index]->flags_10 & 0x40) != 0) {
                        battle_members[index]->flags_10 |= 0x80;
                    } else {
                        battle_members[index]->flags_10 |= 0x40;
                    }
                    break;
                }
                battle_members[index]->byte_FE--;
            }

            battle_slot_state_change(index, 0xC);
            battle_slots[index].value_04 = value;
            battle_slots[index].timer_06 = battle_command_records[index].timer_06;
            object->state_19 = 0xB;
        }
        break;

    case 0xB:
        if (battle_slot_readiness_filter(index, 0xC) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 0xC;
        }
        break;

    case 0xC:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            const BattleCommandMagicAndSmoveTable* table = &magic_records[(u8)battle_command_records[index].timer_06];
            if ((index == value || table->value_16 == 2) &&
                battle_resources_ready() != 1) {
                break;
            }
            battle_slot_update_low_value_flag(index);
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 0xD;
        }
        break;

    case 0xD:
        if (battle_resources_ready() == 1 && battle_slot_readiness_filter(index, 0) != 0) {
            data->flags_04 |= 1;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward;
            battle_piece_tasks[index]->state_19 = 0;
            battle_members[index]->flags_1C &= ~0x00400000u;
        }
        break;
    }
}
