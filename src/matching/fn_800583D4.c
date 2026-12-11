typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandParkMembersTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleCommandParkMembersTaskVec3;

typedef struct BattleCommandParkMembersTaskState {
    s8 index_00;
    u8 pad_01[0xEF];
    u32 flags_F0;
    u8 pad_F4[0x1A4];
    void *list_298;
} BattleCommandParkMembersTaskState;

typedef struct BattleCommandParkMembersTaskModel {
    u8 pad_00[0x30];
    s32 value_30;
} BattleCommandParkMembersTaskModel;

typedef struct BattleCommandParkMembersTaskMiddle {
    u8 pad_00[0x10];
    BattleCommandParkMembersTaskModel *model_10;
    u8 pad_14[0x08];
    BattleCommandParkMembersTaskVec3 vector_1C;
    u8 pad_28[0x04];
    s32 value_2C;
    u8 pad_30[0x1C];
    BattleCommandParkMembersTaskState *state_4C;
} BattleCommandParkMembersTaskMiddle;

typedef struct BattleCommandParkMembersTaskOwner {
    u8 pad_00[0x24];
    BattleCommandParkMembersTaskMiddle *middle_24;
} BattleCommandParkMembersTaskOwner;

typedef struct BattleCommandParkMembersTaskResource {
    u8 pad_00[0x54];
    s16 action_54;
    u8 pad_56[0x06];
    s16 slot_5C;
    u8 pad_5E[0x06];
    s16 threshold_64;
    s16 threshold_66;
} BattleCommandParkMembersTaskResource;

typedef struct BattleCommandParkMembersTaskPayload {
    s16 count_00;
    u8 pad_02[0x02];
    BattleCommandParkMembersTaskOwner *owner_04;
    BattleCommandParkMembersTaskVec3 vectors_08[4];
    f32 values_38[4];
    s8 ids_48[4];
    BattleCommandParkMembersTaskResource *resource_4C;
} BattleCommandParkMembersTaskPayload;

typedef struct BattleCommandParkMembersTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandParkMembersTaskPayload *payload_24;
} BattleCommandParkMembersTaskTask;

typedef struct BattleCommandParkMembersTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandParkMembersTaskGlobals;

extern BattleCommandParkMembersTaskOwner *battle_character_tasks[];
extern BattleCommandParkMembersTaskGlobals battle_state;
extern const f32 lbl_80348820;

extern s32 battle_characters_on_opposite_sides(s8 index, BattleCommandParkMembersTaskOwner *object);
extern BattleCommandParkMembersTaskOwner *battle_character_find_by_id_or_first(s8 index);
extern void battle_vector_copy(BattleCommandParkMembersTaskVec3 *src, BattleCommandParkMembersTaskVec3 *dst);
extern s32 battle_character_start_action_motion(BattleCommandParkMembersTaskOwner *object, s16 action, s16 slot);
extern s16 battle_match_dispatch_list_nodes(BattleCommandParkMembersTaskOwner *object, s32 action, s32 slot, s32 value, void *list);
extern s32 battle_character_restart_looping_motion(BattleCommandParkMembersTaskOwner *object);
extern s32 battle_command_task_abort_check(BattleCommandParkMembersTaskResource *resource, u8 *state);

void battle_command_park_members_task(BattleCommandParkMembersTaskTask *task) {
    BattleCommandParkMembersTaskPayload *payload = task->payload_24;
    BattleCommandParkMembersTaskState *state = payload->owner_04->middle_24->state_4C;
    s16 i;
    s16 count;
    BattleCommandParkMembersTaskOwner *member;
    BattleCommandParkMembersTaskState *member_state;
    s16 saved;

    switch (task->state_19) {
    case 0:
        count = 0;
        payload->ids_48[0] = -1;
        payload->ids_48[1] = -1;
        payload->ids_48[2] = -1;
        payload->ids_48[3] = -1;
        for (i = 0; i < 12; i++) {
            member = battle_character_tasks[i];
            if (member != 0 && count < 4) {
                member_state = member->middle_24->state_4C;
                if (battle_characters_on_opposite_sides(member_state->index_00, payload->owner_04) == 0) {
                    payload->ids_48[count] = member_state->index_00;
                    count++;
                }
            }
            if (count >= 8) {
                break;
            }
        }
        task->state_19 = 1;
        break;

    case 1:
        if (payload->count_00 < payload->resource_4C->threshold_64) {
            break;
        }
        saved = 0;
        for (i = 0; i < 4; i++) {
            if (payload->ids_48[i] >= 0) {
                BattleCommandParkMembersTaskOwner *candidate = battle_character_find_by_id_or_first(payload->ids_48[i]);
                member_state = candidate->middle_24->state_4C;
                battle_vector_copy(&candidate->middle_24->vector_1C, &payload->vectors_08[i]);
                payload->values_38[saved] = (f32)candidate->middle_24->value_2C;
                candidate->middle_24->vector_1C.x = lbl_80348820;
                candidate->middle_24->vector_1C.y = lbl_80348820;
                candidate->middle_24->vector_1C.z = lbl_80348820;
                candidate->middle_24->value_2C = 0;
                member_state->flags_F0 |= 0x40000000u;
                if (payload->ids_48[i] != state->index_00) {
                    battle_character_start_action_motion(candidate, payload->resource_4C->action_54,
                                payload->resource_4C->slot_5C);
                    battle_match_dispatch_list_nodes(candidate, payload->resource_4C->action_54,
                                payload->resource_4C->slot_5C,
                                candidate->middle_24->model_10->value_30,
                                member_state->list_298);
                }
                saved++;
            }
        }
        task->state_19 = 2;

    case 2:
        if (payload->count_00 == payload->resource_4C->threshold_66) {
            for (i = 0; i < 4; i++) {
                if (payload->ids_48[i] >= 0) {
                    member = battle_character_find_by_id_or_first(payload->ids_48[i]);
                    member_state = member->middle_24->state_4C;

                    battle_vector_copy(&payload->vectors_08[i], &member->middle_24->vector_1C);
                    member->middle_24->value_2C = (s32)payload->values_38[i];
                    member_state->flags_F0 &= ~0x40000000u;
                    if (payload->ids_48[i] != state->index_00) {
                        battle_character_restart_looping_motion(member);
                    }
                }
            }
            task->state_19 = 0xFA;
        }
        break;

    case 0xF9:
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;

    }

    payload->count_00++;
    battle_command_task_abort_check(payload->resource_4C, &task->state_19);
}
