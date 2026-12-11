typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCommandRanbuHaichiTaskState {
    s8 index_00;
    char pad_01[3];
    s8 index_04;
    char pad_05[1];
    s16 flags_06;
    char pad_08[0xE4];
    u32 flags_EC;
    u32 flags_F0;
} BattleCommandRanbuHaichiTaskState;

typedef struct BattleCommandRanbuHaichiTaskInner {
    char pad_00[0x1C];
    Vec3f position_1C;
    char pad_28[4];
    u32 value_2C;
    char pad_30[0x1C];
    BattleCommandRanbuHaichiTaskState *state_4C;
} BattleCommandRanbuHaichiTaskInner;

typedef struct BattleCommandRanbuHaichiTaskObject {
    char pad_00[0x24];
    BattleCommandRanbuHaichiTaskInner *inner_24;
} BattleCommandRanbuHaichiTaskObject;

typedef struct BattleCommandRanbuHaichiTaskTarget {
    char pad_00[6];
    s16 flags_06;
    char pad_08[8];
    s16 start_10;
    s16 finish_12;
    Vec3f position_14;
    f32 scale_20;
    Vec3f position_24;
    f32 scale_30;
} BattleCommandRanbuHaichiTaskTarget;

typedef struct BattleCommandRanbuHaichiTaskPayload {
    u16 count_00;
    char pad_02[2];
    BattleCommandRanbuHaichiTaskObject *object_04;
    BattleCommandRanbuHaichiTaskObject *object_08;
    Vec3f saved_0C;
    Vec3f saved_18;
    int value_24;
    int value_28;
    BattleCommandRanbuHaichiTaskTarget *target_2C;
    s8 mode_30;
} BattleCommandRanbuHaichiTaskPayload;

typedef struct BattleCommandRanbuHaichiTaskNode {
    char pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    char pad_1A[0xA];
    BattleCommandRanbuHaichiTaskPayload *payload_24;
} BattleCommandRanbuHaichiTaskNode;

typedef struct BattleCommandRanbuHaichiTaskGlobals {
    char pad_00[0x1C4];
    int active_1C4;
} BattleCommandRanbuHaichiTaskGlobals;

extern BattleCommandRanbuHaichiTaskGlobals battle_state;
extern const f32 lbl_80348700;
extern const f32 lbl_80348708;
extern const f32 lbl_8034873C;

extern BattleCommandRanbuHaichiTaskObject *battle_character_resolve_partner(BattleCommandRanbuHaichiTaskObject *object);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void direction_angles_from_a_to_b(void *context, Vec3f *previous, Vec3f *current);
extern void battle_vector_from_angle(f32 *out, f32 scale, int angle);
extern int battle_command_task_abort_check(BattleCommandRanbuHaichiTaskTarget *target, u8 *state);

void battle_command_ranbu_haichi_task(void *arg0) {
    BattleCommandRanbuHaichiTaskNode *node = arg0;
    BattleCommandRanbuHaichiTaskPayload *payload = node->payload_24;
    BattleCommandRanbuHaichiTaskState *state;
    BattleCommandRanbuHaichiTaskState *stateB;
    int angles[3];
    Vec3f delta;

    switch (node->state_19) {
    case 0:
        if (payload->count_00 < payload->target_2C->start_10) {
            goto advance;
        }

        state = payload->object_04->inner_24->state_4C;
        if ((lbl_80348708 == payload->target_2C->position_24.x &&
             lbl_80348708 == payload->target_2C->position_24.y &&
             lbl_80348708 == payload->target_2C->position_24.z &&
             lbl_80348708 == payload->target_2C->scale_30) ||
            state->index_00 == state->index_04) {
            payload->mode_30 = 1;
        }
        if (payload->target_2C->flags_06 & 0x4000) {
            payload->mode_30 = 2;
        }

        switch (payload->mode_30) {
        case 0:
        case 1:
            battle_vector_copy(&payload->object_04->inner_24->position_1C,
                        &payload->saved_0C);
            battle_vector_copy(&payload->target_2C->position_14,
                         &payload->object_04->inner_24->position_1C);
            payload->value_24 = payload->object_04->inner_24->value_2C;
            payload->object_04->inner_24->position_1C.y =
                payload->saved_0C.y;
            payload->object_04->inner_24->value_2C =
                (int)(lbl_80348700 * payload->target_2C->scale_20);
            break;
        }

        switch (payload->mode_30) {
        case 0:
        case 2: {
            payload->object_08 = battle_character_resolve_partner(payload->object_04);
            stateB = payload->object_08->inner_24->state_4C;
            battle_vector_copy(&payload->object_08->inner_24->position_1C,
                        &payload->saved_18);
            battle_vector_copy(&payload->target_2C->position_24,
                        &payload->object_08->inner_24->position_1C);
            payload->value_28 = payload->object_08->inner_24->value_2C;
            payload->object_08->inner_24->position_1C.y =
                payload->saved_18.y;
            payload->object_08->inner_24->value_2C =
                (int)(lbl_80348700 * payload->target_2C->scale_30);
            stateB->flags_F0 |= 0x40000000U;
            stateB->flags_F0 |= 0x80;
            break;
        }
        }

        switch (payload->mode_30) {
        case 0:
        case 1:
            state = payload->object_04->inner_24->state_4C;
            state->flags_F0 |= 0x40000000U;
            state->flags_F0 |= 0x80;
            break;
        }

        switch (payload->mode_30) {
        case 0:
            if (state->flags_EC & 0x00200000U) {
                direction_angles_from_a_to_b(angles, &payload->object_04->inner_24->position_1C,
                            &payload->object_08->inner_24->position_1C);
                battle_vector_from_angle(&delta.x, lbl_8034873C, angles[1]);
                payload->object_04->inner_24->position_1C.x += delta.x;
                payload->object_04->inner_24->position_1C.z += delta.z;
            }
            state = payload->object_08->inner_24->state_4C;
            state->flags_F0 |= 0x40000000U;
            state->flags_F0 |= 0x80;
            if (state->flags_EC & 0x00200000U) {
                direction_angles_from_a_to_b(angles, &payload->object_08->inner_24->position_1C,
                            &payload->object_04->inner_24->position_1C);
                battle_vector_from_angle(&delta.x, lbl_8034873C, angles[1]);
                payload->object_08->inner_24->position_1C.x += delta.x;
                payload->object_08->inner_24->position_1C.z += delta.z;
            }
            break;
        }
        node->state_19 = 1;
    case 1:
    finish:
        if (payload->count_00 == payload->target_2C->finish_12) {
            switch (payload->mode_30) {
            case 0:
            case 1:
                battle_vector_copy(&payload->saved_0C,
                            &payload->object_04->inner_24->position_1C);
                payload->object_04->inner_24->value_2C = payload->value_24;
                state = payload->object_04->inner_24->state_4C;
                state->flags_F0 &= 0xBFFFFFFF;
                state->flags_F0 &= 0xFFFFFF7F;
                break;
            }
            switch (payload->mode_30) {
            case 0:
            case 2: {
                battle_vector_copy(&payload->saved_18,
                            &payload->object_08->inner_24->position_1C);
                payload->object_08->inner_24->value_2C = payload->value_28;
                state = payload->object_08->inner_24->state_4C;
                state->flags_F0 &= 0xBFFFFFFF;
                state->flags_F0 &= 0xFFFFFF7F;
                break;
            }
            }
            node->state_19 = 0xFA;
            goto advance;
        }
        break;
    case 0xF9:
    case 0xFA:
        node->flags_18 |= 0x40;
        battle_state.active_1C4--;
        return;
    default:
        goto advance;
    }

advance:
    payload->count_00++;
    battle_command_task_abort_check(payload->target_2C, (u8 *)&node->state_19);
}
