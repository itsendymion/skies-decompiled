typedef unsigned char u8;
typedef signed short s16;
typedef float f32;

typedef struct BattleCommandFpFloatTaskPayload {
    void *context_00;
    f32 value_04;
    s16 value_08;
    u8 pad_0A[2];
} BattleCommandFpFloatTaskPayload;

typedef struct BattleCommandFpFloatTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandFpFloatTaskPayload *payload_24;
} BattleCommandFpFloatTaskTask;

typedef struct BattleCommandFpFloatTaskSharedState {
    u8 pad_00[0x18];
    f32 value_18;
    u8 pad_1C[4];
    f32 value_20;
    u8 pad_24[0x64];
    s16 value_88;
} BattleCommandFpFloatTaskSharedState;

extern BattleCommandFpFloatTaskSharedState *battle_cut_record;

void battle_command_fp_float_task(BattleCommandFpFloatTaskTask *task)
{
    BattleCommandFpFloatTaskPayload *payload = task->payload_24;

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        battle_cut_record->value_88 = 0;
        payload->value_04 = (f32)((battle_cut_record->value_18 - battle_cut_record->value_20) /
                                  (f32)payload->value_08);
        /* fall through */
    case 1:
        battle_cut_record->value_20 += payload->value_04;
        if (battle_cut_record->value_20 >= battle_cut_record->value_18) {
            battle_cut_record->value_20 = battle_cut_record->value_18;
            task->state_19 = 2;
        }
        break;
    case 2:
        task->state_19 = 3;
        break;
    case 3:
        task->flags_18 |= 0x40;
        break;
    }
}
