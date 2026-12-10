typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8005C73CVec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn8005C73CVec3;

typedef struct Fn8005C73CContext {
    s32 value_00;
    s32 value_04;
    s32 value_08;
} Fn8005C73CContext;

typedef struct Fn8005C73CState {
    s8 index_00;
    u8 pad_01[0xEF];
    u32 flags_F0;
} Fn8005C73CState;

typedef struct Fn8005C73CMiddle {
    u8 pad_00[0x1C];
    Fn8005C73CVec3 vector_1C;
    u8 pad_28[0x04];
    s32 value_2C;
    u8 pad_30[0x1C];
    Fn8005C73CState *state_4C;
} Fn8005C73CMiddle;

typedef struct Fn8005C73COwner {
    u8 pad_00[0x24];
    Fn8005C73CMiddle *middle_24;
} Fn8005C73COwner;

typedef struct Fn8005C73CResource {
    u8 pad_00[0x14];
    u32 flags_14;
    s16 threshold_18;
    s16 threshold_1A;
    f32 value_1C;
    f32 value_20;
    s8 count_24;
} Fn8005C73CResource;

typedef struct Fn8005C73CPayload {
    s16 count_00;
    u8 pad_02[0x02];
    Fn8005C73COwner *owner_04;
    s8 ids_08[8];
    Fn8005C73CVec3 vectors_10[8];
    s32 values_70[8];
    Fn8005C73CResource *resource_90;
} Fn8005C73CPayload;

typedef struct Fn8005C73CTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8005C73CPayload *payload_24;
} Fn8005C73CTask;

typedef struct Fn8005C73CGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} Fn8005C73CGlobals;

extern Fn8005C73COwner *battle_character_tasks[12];
extern Fn8005C73CGlobals battle_state;
extern const f32 lbl_80348830;
extern const f32 lbl_80348820;

extern s32 battle_characters_on_opposite_sides(s8 index, Fn8005C73COwner *owner);
extern Fn8005C73COwner *battle_character_resolve_partner(Fn8005C73COwner *owner);
extern Fn8005C73COwner *battle_character_find_by_id_or_first(s8 index);
extern void vector_z_rotate_by_mode(Fn8005C73CVec3 *value, s8 mode, f32 x, f32 z, f32 y);
extern void battle_object_local_to_world(Fn8005C73CVec3 *input, Fn8005C73CVec3 *output,
                         Fn8005C73COwner *owner);
extern void battle_vector_copy(Fn8005C73CVec3 *src, Fn8005C73CVec3 *dst);
extern void direction_angles_from_b_to_a(void *arg0, Fn8005C73CVec3 *arg1,
                        Fn8005C73CVec3 *arg2);
extern void battle_command_task_abort_check(Fn8005C73CResource *resource, u8 *state);

void battle_command_magic_haichi_task(Fn8005C73CTask *task) {
    Fn8005C73CTask *self = task;
    Fn8005C73CPayload *payload = task->payload_24;
    Fn8005C73CMiddle *middle = payload->owner_04->middle_24;
    Fn8005C73CState *state = middle->state_4C;
    Fn8005C73CState *candidate_state;
    s16 i;
    s16 count = 0;

    switch (self->state_19) {
    case 0:
        payload->ids_08[0] = -1;
        payload->ids_08[1] = -1;
        payload->ids_08[2] = -1;
        payload->ids_08[3] = -1;
        payload->ids_08[4] = -1;
        payload->ids_08[5] = -1;
        payload->ids_08[6] = -1;
        payload->ids_08[7] = -1;
        for (i = 0; i < 12; i++) {
            Fn8005C73COwner *candidate = battle_character_tasks[i];
            if (candidate != 0) {
                candidate_state = candidate->middle_24->state_4C;
                if (state->index_00 != candidate_state->index_00) {
                    if ((payload->resource_90->flags_14 & 0x40000000) != 0) {
                        if (battle_characters_on_opposite_sides(candidate_state->index_00,
                                       payload->owner_04) != 0) {
                            payload->ids_08[count] = candidate_state->index_00;
                            count++;
                        }
                    } else {
                        if (battle_characters_on_opposite_sides(candidate_state->index_00,
                                       payload->owner_04) == 0) {
                            payload->ids_08[count] = candidate_state->index_00;
                            count++;
                        }
                    }
                }
            }
            if (count >= 8) {
                break;
            }
        }
        self->state_19 = 1;
        break;

    case 1: {
        Fn8005C73CVec3 delta;
        Fn8005C73CVec3 transformed;
        Fn8005C73CContext context;
        Fn8005C73CVec3 source;
        s32 selected_value;
        Fn8005C73COwner *selected;
        f32 step;

        if (payload->count_00 < payload->resource_90->threshold_18) {
            break;
        }
        step = lbl_80348830 / (f32)payload->resource_90->count_24;
        if ((payload->resource_90->flags_14 & 0x80000000) != 0) {
            selected = battle_character_resolve_partner(payload->owner_04);
        } else {
            selected = payload->owner_04;
        }
        battle_vector_copy(&selected->middle_24->vector_1C, &source);
        selected_value = selected->middle_24->value_2C;
        for (i = 0; i < 8; i++) {
            if (payload->ids_08[i] >= 0) {
                Fn8005C73COwner *candidate = battle_character_find_by_id_or_first(payload->ids_08[i]);
                candidate_state = candidate->middle_24->state_4C;
                battle_vector_copy(&candidate->middle_24->vector_1C,
                            &payload->vectors_10[i]);
                payload->values_70[count] = candidate->middle_24->value_2C;
                vector_z_rotate_by_mode(&delta, 0, lbl_80348820,
                            (f32)i * step + payload->resource_90->value_20,
                            payload->resource_90->value_1C);
                battle_object_local_to_world(&delta, &transformed, selected);
                battle_vector_copy(&transformed, &candidate->middle_24->vector_1C);
                if ((payload->resource_90->flags_14 & 0x20000000) != 0) {
                    direction_angles_from_b_to_a(&context, &transformed, &source);
                    candidate->middle_24->value_2C = context.value_04;
                } else {
                    candidate->middle_24->value_2C = selected_value;
                }
                {
                    u32 flags = candidate_state->flags_F0;
                    flags |= 0x40000000;
                    candidate_state->flags_F0 = flags;
                }
                count++;
            }
        }
        self->state_19 = 2;
    }

    case 2:
        if (payload->count_00 == payload->resource_90->threshold_1A) {
            for (i = 0; i < 8; i++) {
                if (payload->ids_08[i] >= 0) {
                    Fn8005C73COwner *candidate = battle_character_find_by_id_or_first(payload->ids_08[i]);
                    candidate_state = candidate->middle_24->state_4C;
                    battle_vector_copy(&payload->vectors_10[i],
                                &candidate->middle_24->vector_1C);
                    candidate->middle_24->value_2C = payload->values_70[i];
                    candidate_state->flags_F0 &= ~0x40000000u;
                }
            }
            self->state_19 = 0xFA;
        }
        break;

    case 0xF9:
    case 0xFA:
        self->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;

    default:
        break;
    }

    payload->count_00++;
    battle_command_task_abort_check(payload->resource_90, &self->state_19);
}
