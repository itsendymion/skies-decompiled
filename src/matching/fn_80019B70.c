typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleCharacterMotionSequenceTaskPayload {
    s8 index_00;
    char pad_01[0x3];
    struct BattleCharacterMotionSequenceTaskObject *object_04;
    void *object_08;
    s16 values_0C[6];
} BattleCharacterMotionSequenceTaskPayload;

typedef struct BattleCharacterMotionSequenceTaskState {
    char pad_00[0x6];
    s16 field_06;
    char pad_08[0x10];
    s16 field_18;
    s16 field_1A;
    char pad_1C[0xD0];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x40];
    s32 field_134;
} BattleCharacterMotionSequenceTaskState;

typedef struct BattleCharacterMotionSequenceTaskInner {
    char pad_00[0x4C];
    BattleCharacterMotionSequenceTaskState *state_4C;
} BattleCharacterMotionSequenceTaskInner;

typedef struct BattleCharacterMotionSequenceTaskObject {
    char pad_00[0x24];
    BattleCharacterMotionSequenceTaskInner *inner_24;
} BattleCharacterMotionSequenceTaskObject;

typedef struct BattleCharacterMotionSequenceTaskTask {
    char pad_00[0x18];
    char state_18;
    unsigned char state_19;
    char pad_1A[0xA];
    BattleCharacterMotionSequenceTaskPayload *payload_24;
} BattleCharacterMotionSequenceTaskTask;

extern void *battle_debug_root;
extern s32 current_battle_phase;

void battle_character_motion_sequence_task(BattleCharacterMotionSequenceTaskTask *task) {
    BattleCharacterMotionSequenceTaskPayload *payload = task->payload_24;
    BattleCharacterMotionSequenceTaskState *state = payload->object_04->inner_24->state_4C;

    if (payload->values_0C[0] == 0) {
        task->state_19 = 4;
    }

    switch (task->state_19) {
    case 0:
        {
            u32 flags = state->flags_EC;
            flags |= 0x40010000;
            state->flags_EC = flags;
        }
        state->field_134 = 1;
        state->field_18 = payload->values_0C[(s8)payload->index_00];
        state->field_1A = payload->values_0C[(s8)payload->index_00 + 3];
        payload->index_00 = 1;
        task->state_19 = 1;
        return;
    case 1:
        {
            u32 flags = state->flags_EC;
            flags |= 0x40000000;
            state->flags_EC = flags;
        }
        if (state->field_06 != state->field_18) {
            return;
        }
        task->state_19 = 2;
        return;
    case 2:
        {
            u32 flags = state->flags_EC;
            flags |= 0x40000000;
            state->flags_EC = flags;
        }
        if (payload->values_0C[(s8)payload->index_00] == 0) {
            task->state_19 = 4;
            return;
        }
        if (state->field_134 == 0) {
            return;
        }
        state->field_18 = payload->values_0C[(s8)payload->index_00];
        state->field_1A = payload->values_0C[(s8)payload->index_00 + 3];
        payload->index_00++;
        if ((s8)payload->index_00 < 3 &&
            payload->values_0C[(s8)payload->index_00] != 0) {
            return;
        }
        task->state_19 = 3;
        return;
    case 3:
        if ((payload->values_0C[1] == 5 ||
             payload->values_0C[1] == 4) &&
            payload->values_0C[0] == 11) {
            state->flags_F0 |= 4;
        }
        state->flags_EC &= 0xBFFEFFFF;
        task->state_19 = 4;
        return;
    case 4:
        if (state->field_134 == 0) {
            return;
        }
        if (battle_debug_root == 0) {
            if (current_battle_phase != 5) {
                return;
            }
            state->flags_F0 &= 0xFFFFFFFB;
            task->state_18 |= 0x40;
        } else {
            state->flags_F0 &= 0xFFFFFFFB;
            task->state_18 |= 0x40;
        }
        return;
    default:
        return;
    }
}
