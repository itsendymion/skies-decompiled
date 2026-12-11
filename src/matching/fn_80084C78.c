typedef signed short s16;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandVyseSpecialFirstStatus {
    s32 state_00;
    s8 value_04;
    char pad_05[8];
    u8 byte_0D;
    char pad_0E[0x12];
} BattleCommandVyseSpecialFirstStatus;

typedef struct BattleCommandVyseSpecialFirstData {
    s16 index_00;
    char pad_02[2];
    u32 flags_04;
    char pad_08[0x34];
    s32 value_3C;
} BattleCommandVyseSpecialFirstData;

typedef struct BattleCommandVyseSpecialFirstObject BattleCommandVyseSpecialFirstObject;

struct BattleCommandVyseSpecialFirstObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
    char pad_1A[0x0A];
    BattleCommandVyseSpecialFirstData* data_24;
};

typedef struct BattleCommandVyseSpecialFirstCallback {
    void (*callback_00)(void);
    char pad_04[0x15];
    u8 state_19;
} BattleCommandVyseSpecialFirstCallback;

typedef struct BattleCommandVyseSpecialFirstRuntime {
    char pad_00[4];
    s8 value_04;
    char pad_05;
    s16 timer_06;
    char pad_08[8];
} BattleCommandVyseSpecialFirstRuntime;

typedef struct BattleCommandVyseSpecialFirstGlobal {
    char pad_00[8];
    s16 value_08;
} BattleCommandVyseSpecialFirstGlobal;

extern BattleCommandVyseSpecialFirstStatus battle_command_records[];
extern BattleCommandVyseSpecialFirstRuntime battle_slots[];
extern BattleCommandVyseSpecialFirstCallback* battle_piece_tasks[];
extern BattleCommandVyseSpecialFirstGlobal* party_spirit;
extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_slot_state_change(s16 index, int mode);
extern int battle_slot_resolve_command_against_target(s16 index, s8 value);
extern void battle_effect_apply_to_slot(s16 index, int mode, int value);
extern int battle_resources_ready(void);
extern void battle_piece_task_idle_forward(void);

void battle_command_vyse_special_first(BattleCommandVyseSpecialFirstObject* object) {
    s16 index;
    int value;
    BattleCommandVyseSpecialFirstData* data;
    u8 state;

    data = object->data_24;
    index = data->index_00;
    value = battle_command_records[index].value_04;
    state = object->state_19;

    switch (state) {
    case 0:
        if (battle_slot_readiness_filter(index, 0x16) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 1;
        }
        break;

    case 1:
    {
        s16 previous;

        if (battle_slot_readiness_filter(0, 0) != 0 &&
            battle_slot_resolve_command_against_target(index, value) != 0) {
            previous = data->value_3C;
            data->value_3C = party_spirit->value_08;
            battle_command_records[index].byte_0D = 0;
            battle_effect_apply_to_slot(index, 0, 100);
            data->value_3C = previous;
            battle_slot_state_change(index, 0xC);
            battle_slots[index].value_04 = value;
            battle_slots[index].timer_06 = 0x3C;
            object->state_19 = 0xB;
        }
        break;
    }

    case 0xB:
        if (battle_slot_readiness_filter(index, 0x15) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 0xC;
        }
        break;

    case 0xC:
        if (battle_slot_readiness_filter(index, 0x16) != 0 &&
            battle_resources_ready() == 1) {
            data->flags_04 |= 1;
            battle_piece_tasks[index]->callback_00 = battle_piece_task_idle_forward;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;

    default:
        break;
    }
}
