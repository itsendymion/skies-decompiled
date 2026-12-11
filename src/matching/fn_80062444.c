typedef unsigned char u8;
typedef signed short s16;

typedef struct BattleCommandNomdamageTaskResource {
    u8 pad_00[6];
    s16 value_06;
} BattleCommandNomdamageTaskResource;

typedef struct BattleCommandNomdamageTaskInner {
    u8 pad_00[0x4C];
    BattleCommandNomdamageTaskResource *value_4C;
} BattleCommandNomdamageTaskInner;

typedef struct BattleCommandNomdamageTaskContext {
    u8 pad_00[0x24];
    BattleCommandNomdamageTaskInner *inner_24;
} BattleCommandNomdamageTaskContext;

typedef struct BattleCommandNomdamageTaskPayload {
    BattleCommandNomdamageTaskContext *context_00;
    s16 value_04;
    u8 pad_06[2];
} BattleCommandNomdamageTaskPayload;

typedef struct BattleCommandNomdamageTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandNomdamageTaskPayload *payload_24;
} BattleCommandNomdamageTaskTask;

typedef struct BattleCommandNomdamageTaskSharedState {
    u8 pad_00[0x88];
    s16 value_88;
    s16 value_8A;
    s16 value_8C;
} BattleCommandNomdamageTaskSharedState;

extern BattleCommandNomdamageTaskSharedState *battle_cut_record;
extern int battle_character_start_action_motion(BattleCommandNomdamageTaskContext *context, int action, int slot);

void battle_command_nomdamage_task(BattleCommandNomdamageTaskTask *task)
{
    BattleCommandNomdamageTaskPayload *payload = task->payload_24;

    if (payload->context_00->inner_24->value_4C->value_06 != payload->value_04) {
        task->state_19 = 2;
    }

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        battle_character_start_action_motion(payload->context_00, 0x20, -1);
        battle_cut_record->value_88 = 1;
        battle_cut_record->value_8A = 0;
        battle_cut_record->value_8C = 0xF;
        break;
    case 2:
    case 3:
        task->flags_18 |= 0x40;
        break;
    }
}
