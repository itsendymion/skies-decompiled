typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f { f32 x, y, z; } Vec3f;

typedef struct BattleCommandGatherRingTaskTableEntry {
    u8 pad_00[0x08];
    u32 flags_08;
    u8 pad_0C[0x0C];
} BattleCommandGatherRingTaskTableEntry;

typedef struct BattleCommandGatherRingTaskState {
    s8 index_00;
    u8 pad_01[0x13];
    f32 value_14;
    u8 pad_18[0xC4];
    BattleCommandGatherRingTaskTableEntry *table_DC;
    u8 pad_E0[0x04];
    s16 table_index_E4;
    u8 pad_E6[0x06];
    s32 angle_EC;
    s32 flags_F0;
    u8 pad_F4[0x70];
    f32 value_164;
} BattleCommandGatherRingTaskState;

typedef struct BattleCommandGatherRingTaskInner {
    u8 pad_00[0x1C];
    Vec3f position_1C;
    u8 pad_28[0x04];
    s32 rotation_2C;
    u8 pad_30[0x1C];
    BattleCommandGatherRingTaskState *state_4C;
} BattleCommandGatherRingTaskInner;

typedef struct BattleCommandGatherRingTaskObject {
    u8 pad_00[0x24];
    BattleCommandGatherRingTaskInner *inner_24;
} BattleCommandGatherRingTaskObject;

typedef struct BattleCommandGatherRingTaskResource {
    u8 pad_00[0x14];
    u32 flags_14;
    s16 threshold_18;
    s16 threshold_1A;
    f32 value_1C;
    f32 value_20;
} BattleCommandGatherRingTaskResource;

typedef struct BattleCommandGatherRingTaskPayload {
    s16 count_00;
    u8 pad_02[0x02];
    BattleCommandGatherRingTaskObject *target_04;
    s8 count_08;
    s8 indices_09[8];
    u8 pad_11[3];
    Vec3f positions_14[9];
    s32 rotations_80[8];
    u8 pad_A0[0x04];
    BattleCommandGatherRingTaskResource *resource_A4;
} BattleCommandGatherRingTaskPayload;

typedef struct BattleCommandGatherRingTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandGatherRingTaskPayload *payload_24;
} BattleCommandGatherRingTaskTask;

typedef struct BattleCommandGatherRingTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandGatherRingTaskGlobals;

extern BattleCommandGatherRingTaskGlobals battle_state;
extern BattleCommandGatherRingTaskObject *battle_character_tasks[12];
extern const u8 battle_gather_ring_start[12];
extern const f32 lbl_8034886C;
extern const f32 lbl_803488A0;
extern const f32 lbl_803488A4;

extern s32 battle_mld_add_reference(s32 count);
extern void battle_mld_file_id_release(s32 count);
extern s32 battle_characters_on_opposite_sides(u8 index, BattleCommandGatherRingTaskObject *target);
extern BattleCommandGatherRingTaskObject *battle_character_find_by_id_or_first(s8 index);
extern void battle_vector_copy(Vec3f *src, Vec3f *dst);
extern void vector_z_rotate_by_mode(Vec3f *value, s8 mode, f32 x, f32 z, f32 y);
extern f64 fn_802629B0(f32 y, f32 x);
extern void battle_command_task_abort_check(BattleCommandGatherRingTaskResource *resource, u8 *state);
extern void *memset(void *dst, s32 value, u32 size);

void battle_command_gather_ring_task(BattleCommandGatherRingTaskTask *task) {
    Vec3f value;
    BattleCommandGatherRingTaskPayload *payload;
    BattleCommandGatherRingTaskObject *target;
    BattleCommandGatherRingTaskInner *target_inner;
    BattleCommandGatherRingTaskState *target_state;
    BattleCommandGatherRingTaskState *candidate_state;
    s16 selected = 0;
    s16 i;

    value = *(const Vec3f *)battle_gather_ring_start;
    payload = task->payload_24;
    target = payload->target_04;
    target_inner = target->inner_24;
    target_state = target_inner->state_4C;

    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(1);
        payload->indices_09[0] = -1;
        payload->indices_09[1] = -1;
        payload->indices_09[2] = -1;
        payload->indices_09[3] = -1;
        payload->indices_09[4] = -1;
        payload->indices_09[5] = -1;
        payload->indices_09[6] = -1;
        payload->indices_09[7] = -1;
        for (i = 0; i < 12; i++) {
            BattleCommandGatherRingTaskObject *object = battle_character_tasks[i];
            if (object != 0) {
                candidate_state = object->inner_24->state_4C;
                if ((payload->resource_A4->flags_14 & 0x40000000) != 0) {
                    if (battle_characters_on_opposite_sides(candidate_state->index_00, payload->target_04) != 0) {
                        payload->indices_09[selected++] = candidate_state->index_00;
                    }
                } else if (battle_characters_on_opposite_sides(candidate_state->index_00, payload->target_04) == 0 &&
                           (candidate_state->table_DC[candidate_state->table_index_E4].flags_08 & 0x01000000) == 0) {
                    payload->indices_09[selected++] = candidate_state->index_00;
                }
            }
            if (selected >= 8) {
                break;
            }
        }
        payload->count_08 = selected;
        task->state_19 = 1;
        break;

    case 1:
        if (payload->count_00 < payload->resource_A4->threshold_18) {
            break;
        }
        {
            f32 fraction;
            s16 position;
            if ((payload->resource_A4->flags_14 & 0x40000000) == 0 &&
                (payload->resource_A4->flags_14 & 0x08000000) != 0) {
                fraction = lbl_803488A0 / (f32)(payload->count_08 - 1);
            } else {
                fraction = lbl_803488A0 / (f32)payload->count_08;
            }
            for (i = 0, position = 0; i < 8; i++) {
                if (payload->indices_09[i] >= 0) {
                    BattleCommandGatherRingTaskObject *object = battle_character_find_by_id_or_first(payload->indices_09[i]);
                    candidate_state = object->inner_24->state_4C;
                    battle_vector_copy(&object->inner_24->position_1C, &payload->positions_14[i]);
                    payload->rotations_80[selected] = object->inner_24->rotation_2C;
                    memset(&value, 0, 12);
                    if (payload->count_08 > 1) {
                        if ((payload->resource_A4->flags_14 & 0x40000000) == 0 &&
                            (payload->resource_A4->flags_14 & 0x08000000) != 0 &&
                            candidate_state->index_00 == target_state->index_00) {
                            battle_vector_copy(&value, &object->inner_24->position_1C);
                        } else {
                            vector_z_rotate_by_mode(&value, 0, lbl_8034886C,
                                         (f32)position * fraction + payload->resource_A4->value_20,
                                         payload->resource_A4->value_1C);
                            battle_vector_copy(&value, &object->inner_24->position_1C);
                            position++;
                        }
                    } else {
                        battle_vector_copy(&value, &object->inner_24->position_1C);
                    }
                    if ((payload->resource_A4->flags_14 & 0x20000000) != 0) {
                        f32 angle = (f32)fn_802629B0(value.x, -value.z);
                        object->inner_24->rotation_2C = -(s32)(lbl_803488A4 * angle);
                    } else {
                        object->inner_24->rotation_2C = 0;
                    }
                    candidate_state->flags_F0 |= 0x40000000;
                    candidate_state->value_164 = lbl_8034886C;
                    selected++;
                }
            }
        }
        task->state_19 = 2;
        /* fall through */

    case 2:
        if (payload->count_00 == payload->resource_A4->threshold_1A) {
            for (i = 0; i < 8; i++) {
                if (payload->indices_09[i] >= 0) {
                    BattleCommandGatherRingTaskObject *object = battle_character_find_by_id_or_first(payload->indices_09[i]);
                    candidate_state = object->inner_24->state_4C;
                    battle_vector_copy(&payload->positions_14[i], &object->inner_24->position_1C);
                    object->inner_24->rotation_2C = payload->rotations_80[i];
                    candidate_state->flags_F0 &= ~0x40000000;
                }
            }
            task->state_19 = 0xFA;
        }
        break;

    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(1);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;

    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check(payload->resource_A4, &task->state_19);
}
