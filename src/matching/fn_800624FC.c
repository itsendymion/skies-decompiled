typedef unsigned char u8;
typedef signed short s16;
typedef float f32;

typedef struct BattleCommandFpDamageTaskPayload {
    void *context_00;
    f32 value_04;
    f32 value_08;
    s16 value_0C;
    s16 value_0E;
    s16 value_10;
} BattleCommandFpDamageTaskPayload;

typedef struct BattleCommandFpDamageTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandFpDamageTaskPayload *payload_24;
} BattleCommandFpDamageTaskTask;

typedef struct BattleCommandFpDamageTaskSharedState {
    u8 pad_00[0x0C];
    f32 value_0C;
    u8 pad_10[8];
    f32 value_18;
    u8 pad_1C[4];
    f32 value_20;
} BattleCommandFpDamageTaskSharedState;

extern BattleCommandFpDamageTaskSharedState *battle_cut_record;
extern const f32 lbl_803488F0;
extern void battle_character_start_action_motion(void *context, int action, int slot);

void battle_command_fp_damage_task(BattleCommandFpDamageTaskTask *task)
{
    BattleCommandFpDamageTaskPayload *payload = task->payload_24;
    void *context = payload->context_00;

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        payload->value_04 = (battle_cut_record->value_18 + battle_cut_record->value_0C) /
            (f32)payload->value_0E;
        payload->value_08 = (battle_cut_record->value_18 + battle_cut_record->value_0C) /
            (f32)(payload->value_10 - payload->value_0E);
    case 1:
        battle_cut_record->value_20 -= payload->value_04;
        if (battle_cut_record->value_20 + battle_cut_record->value_0C <= lbl_803488F0) {
            battle_cut_record->value_20 = -battle_cut_record->value_0C;
            task->state_19 = 2;
            battle_character_start_action_motion(context, 0xF, -1);
        }
        break;
    case 2:
        battle_cut_record->value_20 += payload->value_08;
        if (battle_cut_record->value_20 >= battle_cut_record->value_18) {
            battle_cut_record->value_20 = battle_cut_record->value_18;
            task->state_19 = 3;
        }
        break;
    case 3:
        task->state_19 = 4;
        break;
    case 4:
        task->flags_18 |= 0x40;
        break;
    }
}
