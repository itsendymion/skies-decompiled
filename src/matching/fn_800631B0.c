typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct BattleCutCarryActorTaskVec {
    f32 x;
    f32 y;
    f32 z;
} BattleCutCarryActorTaskVec;

typedef struct BattleCutCarryActorTaskTiming {
    u8 pad_00[0x04];
    u32 frames_04;
} BattleCutCarryActorTaskTiming;

typedef struct BattleCutCarryActorTaskRecord {
    u8 id_00;
    u8 pad_01[0x03];
    u8 index_04;
    u8 pad_05;
    s16 anim_06;
    s16 anim_08;
    u8 pad_0a[0x52];
    BattleCutCarryActorTaskTiming *timing_5c;
    u8 pad_60[0x8C];
    u32 flags_ec;
    u32 flags_f0;
    u8 pad_f4[0x70];
    f32 alpha_164;
    u8 pad_168[0x94];
    void *matrix_1fc;
    u8 pad_200[0x08];
    f32 height_208;
} BattleCutCarryActorTaskRecord;

typedef struct BattleCutCarryActorTaskActor {
    u8 pad_00[0x1C];
    f32 position_1c[3];
    s32 rotation_28[3];
    f32 scale_34[3];
    u8 pad_40[0x0C];
    BattleCutCarryActorTaskRecord *record_4c;
} BattleCutCarryActorTaskActor;

typedef struct BattleCutCarryActorTaskContext {
    u8 pad_00[0x24];
    BattleCutCarryActorTaskActor *actor_24;
} BattleCutCarryActorTaskContext;

typedef struct BattleCutCarryActorTaskPayload {
    BattleCutCarryActorTaskContext *context_00;
    f32 start_04[3];
    f32 target_10[3];
    f32 delta_1c[3];
    u8 pad_28[0x0C];
    f32 step_34[3];
    f32 current_40[3];
    f32 center_4c[3];
    f32 offset_58[3];
    f32 scale_64[3];
    f32 radius_70;
    f32 factor_74;
    f32 height_78;
    f32 ground_7c;
    s16 duration_80;
    s16 frames_82;
    s16 mode_84;
    s16 counter_86;
    void *matrix_88;
    s32 rotation_8c[3];
    s16 anim_98;
    s16 anim_9a;
    s16 phase_9c;
    s16 timing_9e;
    s32 grounded_a0;
} BattleCutCarryActorTaskPayload;

typedef struct BattleCutCarryActorTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0A];
    BattleCutCarryActorTaskPayload *payload_24;
} BattleCutCarryActorTaskNode;

typedef struct BattleCutCarryActorTaskShared {
    u8 pad_00[0x04];
    s32 active_04;
    BattleCutCarryActorTaskVec camera_08;
    u8 pad_14[0x0C];
    f32 value_20;
    BattleCutCarryActorTaskVec focus_24;
    u8 pad_30[0x10];
    f32 value_40;
    u8 pad_44[0x0C];
    f32 value_50;
    u8 pad_54[0x18];
    f32 fade_6c;
    u8 pad_70[0x0C];
    u32 flags_7c;
    u8 pad_80[0x02];
    s16 value_82;
    u8 pad_84[0x02];
    s16 value_86;
    s16 value_88;
    s16 value_8a;
    s16 value_8c;
    s16 value_8e;
    s16 index_90;
} BattleCutCarryActorTaskShared;

extern BattleCutCarryActorTaskShared *battle_cut_record;
extern s16 battle_slot_wait_bits;
extern const f32 lbl_803488E8;
extern const f32 lbl_803488EC;
extern const f32 lbl_803488F0;
extern const f32 lbl_80348900;
extern const f32 lbl_80348910;
extern const f32 lbl_80348924;
extern const f32 lbl_8034892C;
extern const f32 lbl_80348934;
extern const f32 lbl_8034893C;
extern const f32 lbl_80348940;
extern const f32 lbl_80348944;
extern const f32 lbl_80348948;
extern const f32 lbl_8034894C;
extern const f32 lbl_80348950;
extern const f32 lbl_80348954;
extern const f32 lbl_80348958;
extern const f32 lbl_8034895C;
extern const f32 lbl_80348960;
extern const f32 lbl_80348964;
extern const f32 lbl_80348968;
extern const f32 lbl_8034896C;
extern const f32 lbl_80348970;
extern const f32 lbl_80348974;
extern const f32 lbl_80348978;
extern const f32 lbl_8034897C;
extern const f32 lbl_80348980;

extern s32 battle_object_test_state_bit21(u8 index);
extern f32 battle_character_height_above_position(u8 index, f32 *position);
extern void battle_character_finish_history_entry(BattleCutCarryActorTaskRecord *record);
extern void battle_character_last_node_position(void *object, f32 *out);
extern void *battle_character_resolve_partner(BattleCutCarryActorTaskContext *source);
extern s32 battle_character_face_character(u8 index, u8 action);
extern void battle_object_prepare_update(void *owner, s16 anim_a, s16 anim_b, s32 flags);
extern void *battle_character_find_by_id_or_first(s8 index);
extern void matrix_translate_then_rotate(void *matrix, f32 *position, s32 *rotation, s32 mode);
extern void vec3_scaled_gap_reduce(f32 *first, f32 *second, f32 *output);
extern void battle_point_rotate_degrees(BattleCutCarryActorTaskVec *input, f32 *output, s32 *rotation);
extern s32 battle_heading_to_point(void *object, f32 x, f32 y);
extern void battle_vector_copy(f32 *src, f32 *dst);
extern f32 battle_distance_3d(BattleCutCarryActorTaskVec *a, BattleCutCarryActorTaskVec *b);
extern void battle_character_start_action_motion(BattleCutCarryActorTaskContext *context, s32 action, s32 slot);
extern void arena_free_list0_clone(void *matrix);
extern void *arena_allocate_tracked(u32 size);
extern f64 fn_80262990(f32 value);
extern f32 angle_sine_16bit(s32 angle);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern f64 __fabs(f64 value);

void battle_cut_carry_actor_task(BattleCutCarryActorTaskNode *node)
{
    BattleCutCarryActorTaskActor *partner_actor;
    BattleCutCarryActorTaskPayload *payload;
    BattleCutCarryActorTaskContext *context;
    void *partner;
    BattleCutCarryActorTaskContext *leader_context;
    BattleCutCarryActorTaskRecord *record;
    BattleCutCarryActorTaskRecord *partner_record;
    BattleCutCarryActorTaskRecord *leader;
    BattleCutCarryActorTaskActor *actor;
    BattleCutCarryActorTaskVec near;
    BattleCutCarryActorTaskVec far;
    s32 offset[3];
    s32 i;

    payload = node->payload_24;
    context = payload->context_00;
    record = payload->context_00->actor_24->record_4c;
    actor = context->actor_24;
    leader_context = battle_character_find_by_id_or_first(battle_cut_record->index_90);
    leader = leader_context->actor_24->record_4c;
    partner = battle_character_resolve_partner(leader_context);
    partner_actor = ((BattleCutCarryActorTaskContext *)partner)->actor_24;
    partner_record = partner_actor->record_4c;
    battle_cut_record->flags_7c &= 0xFDFFFFFF;
    switch (node->state_19) {
    case 0:
        battle_cut_record->flags_7c |= 0x2000000u;
        node->state_19 = 1;
        battle_cut_record->active_04 = 1;
        battle_cut_record->value_86 = payload->frames_82;
        payload->counter_86 = 0;
        leader->flags_ec |= 0x80000u;
        leader->flags_ec |= 0x40000u;
        payload->anim_98 = leader->anim_06;
        payload->anim_9a = leader->anim_08;
        battle_cut_record->value_88 = 0;
        record->flags_f0 |= 0x80000000u;
        if (battle_cut_record->flags_7c & 0x80000000) {
            payload->grounded_a0 = 1;
        } else {
            payload->grounded_a0 = 0;
        }
        battle_slot_wait_bits |= 1 << battle_cut_record->index_90;
        if (payload->mode_84 == 1) {
            if (battle_object_test_state_bit21(record->index_04) != 1) {
                break;
            }
            battle_character_face_character(record->index_04, leader->id_00);
            break;
        }
    case 1:
        battle_cut_record->flags_7c |= 0x2000000u;
        switch (payload->mode_84) {
        case 0:
        case 3:
        case 5:
        case 6:
            node->state_19 = 3;
            break;
        default:
            node->state_19 = 2;
            break;
        }
        battle_cut_record->value_82 = 0;
        battle_vector_copy(actor->position_1c, payload->start_04);
        offset[0] = (s32)(182.04445f * battle_cut_record->focus_24.x) + actor->rotation_28[0];
        offset[1] = (s32)(182.04445f * battle_cut_record->focus_24.y) + actor->rotation_28[1];
        offset[2] = (s32)(182.04445f * battle_cut_record->focus_24.z) + actor->rotation_28[2];
        battle_point_rotate_degrees(&battle_cut_record->camera_08, payload->offset_58, offset);
        switch (payload->mode_84) {
        default:
            if (payload->mode_84 != 6) {
                battle_character_last_node_position(partner, payload->target_10);
                payload->target_10[0] -= payload->offset_58[0];
                payload->target_10[2] -= payload->offset_58[2];
                if (payload->mode_84 != 3) {
                    payload->target_10[1] -= battle_cut_record->value_20 - battle_cut_record->camera_08.y;
                } else {
                    payload->target_10[1] -= (battle_cut_record->value_20 - battle_cut_record->camera_08.y) - payload->height_78;
                }
            } else {
                battle_character_height_above_position(record->index_04, payload->target_10);
                payload->target_10[0] -= payload->offset_58[0];
                payload->target_10[1] -= (battle_cut_record->value_20 + battle_cut_record->camera_08.y) - payload->height_78;
                payload->target_10[2] -= payload->offset_58[2];
            }
            for (i = 0; i < 3; i++) {
                payload->delta_1c[i] = payload->target_10[i] - payload->start_04[i];
                if (0.0f == payload->delta_1c[i]) {
                    payload->step_34[i] = 0.0f;
                } else {
                    payload->step_34[i] = payload->delta_1c[i] / (f32)payload->frames_82;
                }
                if ((f32)__fabs(payload->step_34[i]) <= lbl_80348940) {
                    payload->step_34[i] = 0.0f;
                }
            }
            vec3_scaled_gap_reduce(payload->start_04, payload->target_10, payload->center_4c);
            break;
        case 4:
            battle_character_height_above_position(record->index_04, payload->target_10);
            payload->target_10[0] -= payload->offset_58[0];
            payload->target_10[1] -= (battle_cut_record->value_20 + battle_cut_record->camera_08.y) - payload->height_78;
            payload->target_10[2] -= payload->offset_58[2];
            near.x = lbl_80348900;
            near.y = 0.0f;
            near.z = near.y;
            battle_point_rotate_degrees(&near, payload->delta_1c, actor->rotation_28);
            payload->step_34[0] = payload->delta_1c[0] / lbl_80348900;
            if ((f32)__fabs(payload->step_34[0]) <= lbl_80348940) {
                payload->step_34[0] = 0.0f;
            }
            payload->step_34[1] = 0.0f;
            payload->step_34[2] = payload->delta_1c[2] / lbl_80348900;
            if ((f32)__fabs(payload->step_34[2]) <= lbl_80348940) {
                payload->step_34[2] = 0.0f;
            }
            payload->delta_1c[0] += payload->target_10[0];
            payload->delta_1c[1] += payload->target_10[1];
            payload->delta_1c[2] += payload->target_10[2];
            vec3_scaled_gap_reduce(payload->target_10, payload->delta_1c, payload->center_4c);
            break;
        case 5:
            if (payload->grounded_a0 == 1) {
                payload->matrix_88 = arena_allocate_tracked(0x40);
                matrix_translate_then_rotate(payload->matrix_88, partner_actor->position_1c, partner_actor->rotation_28, 0);
                partner_record->flags_f0 |= 0x40000000u;
                partner_record->matrix_1fc = payload->matrix_88;
            }
            battle_vector_copy(partner_actor->position_1c, payload->target_10);
            payload->target_10[0] -= payload->offset_58[0];
            payload->target_10[2] -= payload->offset_58[2];
            for (i = 0; i < 3; i++) {
                payload->delta_1c[i] = payload->target_10[i] - payload->start_04[i];
                payload->step_34[i] = payload->delta_1c[i] / lbl_80348944;
                if ((f32)__fabs(payload->step_34[i]) <= lbl_80348940) {
                    payload->step_34[i] = 0.0f;
                }
                payload->scale_64[i] = partner_actor->scale_34[i];
            }
            vec3_scaled_gap_reduce(payload->start_04, payload->target_10, payload->center_4c);
            payload->ground_7c = partner_record->height_208;
            break;
        }
        near.x = payload->center_4c[0];
        near.y = 0.0f;
        near.z = payload->center_4c[2];
        far.x = payload->target_10[0];
        far.y = near.y;
        far.z = payload->target_10[2];
        payload->radius_70 = battle_distance_3d(&near, &far);
        payload->counter_86 = 0;
        payload->phase_9c = 0;
        if (payload->mode_84 == 3 || payload->mode_84 == 6) {
            battle_character_start_action_motion(context, 0x1D, 0);
            payload->anim_98 = record->anim_06;
            payload->anim_9a = record->anim_08;
        } else if (payload->mode_84 == 2) {
            battle_cut_record->value_88 = 1;
            battle_cut_record->value_8a = 0;
            battle_cut_record->value_8c = (f32)record->timing_5c->frames_04 - lbl_803488E8;
        }
        break;
    case 2:
        battle_cut_record->flags_7c |= 0x2000000u;
        payload->counter_86++;
        switch (payload->mode_84) {
        case 2:
            battle_cut_record->camera_08.y += payload->height_78 / (f32)payload->duration_80;
            break;
        }
        if (payload->counter_86 >= payload->duration_80) {
            node->state_19 = 3;
            payload->counter_86 = 0;
        }
        break;
    case 3:
        battle_cut_record->flags_7c |= 0x2000000u;
        switch (payload->mode_84) {
        case 1:
            battle_cut_record->value_50 += lbl_80348948;
        case 0:
            payload->counter_86++;
            for (i = 0; i < 3; i++) {
                f32 goal;

                actor->position_1c[i] += payload->step_34[i];
                goal = payload->target_10[i];
                if ((s32)goal == (s32)payload->start_04[i] || (f32)__fabs(payload->step_34[i]) <= lbl_80348940) {
                    continue;
                }
                if (goal >= payload->start_04[i]) {
                    if (actor->position_1c[i] > goal && payload->grounded_a0 == 1) {
                        actor->position_1c[i] = goal;
                    }
                } else if (actor->position_1c[i] < goal && payload->grounded_a0 == 1) {
                    actor->position_1c[i] = goal;
                }
            }
            if (payload->counter_86 >= payload->frames_82) {
                if (payload->grounded_a0 == 1) {
                    node->state_19 = 4;
                    payload->counter_86 = 0;
                    battle_vector_copy(actor->position_1c, payload->current_40);
                    battle_object_prepare_update(leader_context, payload->anim_98, payload->anim_9a, 0);
                } else {
                    if (payload->counter_86 == payload->frames_82) {
                        battle_object_prepare_update(leader_context, payload->anim_98, payload->anim_9a, 0);
                    }
                    battle_cut_record->fade_6c -= 0.2f;
                    if (battle_cut_record->fade_6c <= -1.0f) {
                        battle_cut_record->fade_6c = -1.0f;
                        node->state_19 = 5;
                        payload->counter_86 = 0;
                        battle_vector_copy(payload->start_04, actor->position_1c);
                        battle_cut_record->value_50 = 0.0f;
                        if (battle_cut_record->value_8e == -1) {
                            battle_character_start_action_motion(context, 2, -1);
                        } else {
                            battle_character_start_action_motion(context, 0x1D, battle_cut_record->value_8e);
                        }
                        battle_cut_record->value_82 = -1;
                    }
                }
                battle_character_finish_history_entry(leader);
            }
            break;
        case 2:
        case 7:
            payload->counter_86++;
            if (payload->counter_86 > 0x14 && payload->counter_86 < payload->timing_9e) {
                battle_cut_record->camera_08.y -= (lbl_80348900 + payload->height_78) / (f32)(payload->timing_9e - 0x14);
            } else if (payload->counter_86 == payload->timing_9e) {
                battle_object_prepare_update(leader_context, payload->anim_98, payload->anim_9a, 0);
            }
            if (payload->counter_86 > payload->frames_82) {
                battle_character_finish_history_entry(leader);
                node->state_19 = 4;
                payload->counter_86 = 0;
                battle_cut_record->value_82 = -1;
            }
            break;
        case 3:
        case 6:
            switch (payload->phase_9c) {
            case 0:
                payload->counter_86++;
                if (payload->counter_86 > 7) {
                    battle_cut_record->fade_6c -= lbl_8034894C;
                }
                if (payload->counter_86 > 0xF) {
                    payload->phase_9c++;
                    payload->counter_86 = 0;
                    battle_cut_record->fade_6c = -1.0f;
                    actor->position_1c[0] = payload->target_10[0] - payload->offset_58[0] * payload->factor_74;
                    actor->position_1c[1] = payload->target_10[1];
                    actor->position_1c[2] = payload->target_10[2] - payload->offset_58[2] * payload->factor_74;
                    battle_character_start_action_motion(context, payload->anim_98, payload->anim_9a);
                    battle_cut_record->value_88 = 4;
                }
                break;
            case 1:
                battle_cut_record->fade_6c += lbl_803488E8 / (f32)payload->duration_80;
                if (battle_cut_record->fade_6c >= 0.0f) {
                    payload->phase_9c++;
                    battle_cut_record->fade_6c = 0.0f;
                    if (payload->mode_84 != 6 || payload->grounded_a0 != 0) {
                        battle_cut_record->value_88 = 0;
                    } else {
                        battle_cut_record->value_88 = 1;
                        battle_cut_record->value_8a = 0;
                        battle_cut_record->value_8c = 0x1B;
                    }
                }
                break;
            default:
                payload->counter_86++;
                if (payload->counter_86 == payload->timing_9e) {
                    battle_object_prepare_update(leader_context, payload->anim_98, payload->anim_9a, 0);
                }
                if (payload->counter_86 > payload->frames_82) {
                    battle_character_finish_history_entry(leader);
                    node->state_19 = 4;
                }
                break;
            }
            break;
        case 4:
            switch (payload->counter_86) {
            case 0:
                battle_cut_record->fade_6c -= lbl_803488E8 / (f32)payload->duration_80;
                if (battle_cut_record->fade_6c <= -1.0f) {
                    payload->counter_86++;
                    record->alpha_164 = -1.0f;
                    battle_cut_record->fade_6c = -1.0f;
                    actor->position_1c[0] = payload->target_10[0];
                    actor->position_1c[1] = lbl_80348950 + payload->target_10[1];
                    actor->position_1c[2] = payload->target_10[2];
                }
                break;
            case 1:
                battle_cut_record->fade_6c = 0.0f;
            default:
                actor->position_1c[1] = (lbl_80348950 + payload->target_10[1]) -
                                       lbl_8034892C * (f32)(payload->counter_86 * payload->counter_86);
                payload->counter_86++;
                if (payload->grounded_a0 == 1) {
                    if (actor->position_1c[1] <= payload->target_10[1]) {
                        actor->position_1c[1] = payload->target_10[1];
                        payload->counter_86 = 0;
                        battle_vector_copy(actor->position_1c, payload->current_40);
                        node->state_19 = 4;
                        battle_object_prepare_update(leader_context, payload->anim_98, payload->anim_9a, 0);
                        battle_character_finish_history_entry(leader);
                    }
                } else {
                    if (payload->counter_86 == 8) {
                        battle_object_prepare_update(leader_context, payload->anim_98, payload->anim_9a, 0);
                        battle_character_finish_history_entry(leader);
                    }
                    if (actor->position_1c[1] <= payload->height_78 - battle_cut_record->value_20) {
                        actor->position_1c[1] = payload->height_78 - battle_cut_record->value_20;
                        payload->counter_86 = 0;
                        node->state_19 = 4;
                    }
                }
                break;
            }
            break;
        case 5: {
            s16 counter = payload->counter_86;

            if (counter <= 0x11) {
                actor->position_1c[1] += lbl_8034892C;
                actor->scale_34[0] += 0.2f;
                actor->scale_34[1] += 0.2f;
                actor->scale_34[2] += 0.2f;
            } else if (counter <= 0x36) {
                if (counter == 0x12) {
                    ((BattleCutCarryActorTaskContext *)partner)->actor_24->rotation_28[1] =
                        battle_heading_to_point(((BattleCutCarryActorTaskContext *)partner)->actor_24, context->actor_24->position_1c[0],
                                    context->actor_24->position_1c[2]);
                }
                if (payload->grounded_a0 == 1) {
                    matrix_translate_then_rotate(payload->matrix_88, partner_actor->position_1c, partner_actor->rotation_28, 0);
                    payload->current_40[0] = 0.0f;
                    payload->current_40[1] = lbl_80348954;
                    payload->current_40[2] = 0.0f;
                    render_matrix_translate(payload->matrix_88, payload->current_40[0], payload->current_40[1], payload->current_40[2]);
                    payload->current_40[0] = 0.0f;
                    payload->current_40[1] = lbl_80348954 * (((f32)payload->counter_86 - lbl_8034895C) / lbl_80348960) +
                                            lbl_80348958;
                    payload->current_40[2] = (payload->radius_70 * (f32)(payload->counter_86 - 0x12)) / lbl_8034895C;
                    payload->rotation_8c[0] = 0;
                    payload->rotation_8c[1] = 0;
                    payload->rotation_8c[2] += (s32)(182.04445f * ((f32)payload->counter_86 - lbl_8034895C));
                    render_matrix_rotate_zyx(payload->matrix_88, payload->rotation_8c[0], payload->rotation_8c[1],
                                payload->rotation_8c[2]);
                    render_matrix_translate(payload->matrix_88, payload->current_40[0], payload->current_40[1], payload->current_40[2]);
                    partner_actor->scale_34[0] = payload->scale_64[0] - payload->scale_64[0] * (((f32)payload->counter_86 - lbl_8034895C) / lbl_80348944);
                    partner_actor->scale_34[1] = payload->scale_64[1] - payload->scale_64[1] * (((f32)payload->counter_86 - lbl_8034895C) / lbl_80348944);
                    partner_actor->scale_34[2] = payload->scale_64[2] - payload->scale_64[2] * (((f32)payload->counter_86 - lbl_8034895C) / lbl_80348944);
                    partner_record->height_208 -= (lbl_803488E8 + payload->ground_7c) / lbl_80348900;
                    if (partner_record->height_208 <= -1.0f) {
                        partner_record->height_208 = -1.0f;
                    }
                } else if (payload->counter_86 == 0x13) {
                    battle_object_prepare_update(leader_context, payload->anim_98, payload->anim_9a, 0);
                }
            } else if (counter > 0x51) {
                if (counter <= 0x58) {
                    if (payload->grounded_a0 == 1) {
                        matrix_translate_then_rotate(payload->matrix_88, partner_actor->position_1c, partner_actor->rotation_28, 0);
                        payload->current_40[0] = 0.0f;
                        payload->current_40[1] = lbl_80348954 - lbl_80348954 * (((f32)payload->counter_86 - lbl_80348964) / lbl_80348968);
                        payload->current_40[2] = lbl_80348934 * payload->radius_70 -
                                                (payload->radius_70 * (f32)(payload->counter_86 - 0x52)) / lbl_8034896C;
                        render_matrix_translate(payload->matrix_88, payload->current_40[0], payload->current_40[1], payload->current_40[2]);
                        partner_actor->scale_34[0] = payload->scale_64[0] * (((f32)payload->counter_86 - lbl_80348964) / lbl_80348970);
                        partner_actor->scale_34[1] = payload->scale_64[1] * (((f32)payload->counter_86 - lbl_80348964) / lbl_80348970);
                        partner_actor->scale_34[2] = payload->scale_64[2] * (((f32)payload->counter_86 - lbl_80348964) / lbl_80348970);
                        partner_record->height_208 += (lbl_803488E8 + payload->ground_7c) / lbl_80348924;
                        if (partner_record->height_208 >= payload->ground_7c) {
                            partner_record->height_208 = payload->ground_7c;
                        }
                    }
                } else {
                    battle_character_finish_history_entry(leader);
                    node->state_19 = 4;
                    payload->counter_86 = 0;
                    battle_cut_record->value_82 = -1;
                    partner_record->flags_f0 &= 0xBFFFFFFF;
                    partner_actor->scale_34[0] = payload->scale_64[0];
                    partner_actor->scale_34[1] = payload->scale_64[1];
                    partner_actor->scale_34[2] = payload->scale_64[2];
                    partner_record->matrix_1fc = 0;
                    if (payload->grounded_a0 == 1) {
                        battle_object_prepare_update(leader_context, payload->anim_98, payload->anim_9a, 0);
                    }
                }
            }
            payload->counter_86++;
            break;
        }
        }
        break;
    case 4:
        battle_cut_record->flags_7c |= 0x2000000u;
        switch (payload->mode_84) {
        case 0: {
            f32 angle;

            for (i = 0; i < 3; i++) {
                f32 home;

                payload->current_40[i] -= payload->step_34[i];
                actor->position_1c[i] = payload->current_40[i];
                home = payload->start_04[i];
                if ((s32)home == (s32)payload->target_10[i] || (f32)__fabs(payload->step_34[i]) <= lbl_80348940) {
                    continue;
                }
                if (home < payload->target_10[i]) {
                    if (actor->position_1c[i] < home) {
                        payload->current_40[i] = home;
                        actor->position_1c[i] = home;
                    }
                } else if (actor->position_1c[i] > home) {
                    payload->current_40[i] = home;
                    actor->position_1c[i] = home;
                }
            }
            payload->counter_86++;
            near.x = payload->center_4c[0];
            near.y = 0.0f;
            near.z = payload->center_4c[2];
            far.x = actor->position_1c[0];
            far.y = near.y;
            far.z = actor->position_1c[2];
            angle = fn_80262990(battle_distance_3d(&near, &far) / payload->radius_70);
            actor->position_1c[1] =
                lbl_8034892C * (payload->radius_70 * angle_sine_16bit((s32)(lbl_80348974 * angle))) + actor->position_1c[1];
            if (payload->counter_86 >= payload->frames_82) {
                node->state_19 = 6;
                battle_cut_record->value_82 = -1;
            }
            break;
        }
        case 1:
            battle_cut_record->value_50 += lbl_80348948;
        case 3:
        case 6:
            payload->counter_86++;
            if (payload->counter_86 > payload->duration_80) {
                battle_cut_record->fade_6c -= lbl_803488E8 / (f32)payload->frames_82;
                if (battle_cut_record->fade_6c <= -1.0f) {
                    battle_cut_record->fade_6c = -1.0f;
                    actor->position_1c[0] = payload->start_04[0];
                    actor->position_1c[1] = payload->start_04[1];
                    actor->position_1c[2] = payload->start_04[2];
                    node->state_19 = 5;
                    payload->counter_86 = 0;
                    if (battle_cut_record->value_8e == -1) {
                        battle_character_start_action_motion(context, 2, -1);
                    } else {
                        battle_character_start_action_motion(context, 0x1D, battle_cut_record->value_8e);
                    }
                    battle_cut_record->value_88 = 0;
                    battle_cut_record->value_82 = -1;
                    battle_cut_record->value_50 = 0.0f;
                }
            }
            break;
        case 2:
        case 7:
            payload->counter_86++;
            battle_cut_record->camera_08.y += lbl_80348900 / (f32)payload->duration_80;
            if (battle_cut_record->camera_08.y >= 0.0f) {
                battle_cut_record->camera_08.y = 0.0f;
            }
            if (payload->counter_86 > payload->duration_80) {
                node->state_19 = 6;
                battle_cut_record->value_88 = 0;
            }
            break;
        case 4:
            if (payload->grounded_a0 == 1) {
                f32 distance;

                payload->current_40[0] += payload->step_34[0];
                actor->position_1c[0] = payload->current_40[0];
                payload->current_40[1] += payload->step_34[1];
                actor->position_1c[1] = payload->current_40[1];
                payload->current_40[2] += payload->step_34[2];
                actor->position_1c[2] = payload->current_40[2];
                battle_cut_record->value_50 -= lbl_80348900;
                near.x = payload->center_4c[0];
                near.y = 0.0f;
                near.z = payload->center_4c[2];
                far.x = actor->position_1c[0];
                far.y = near.y;
                far.z = actor->position_1c[2];
                distance = battle_distance_3d(&near, &far);
                actor->position_1c[1] += lbl_80348924 - 0.2f * distance * distance;
            }
            if (payload->counter_86 > 10) {
                battle_cut_record->fade_6c -= 0.2f;
                if (battle_cut_record->fade_6c <= -1.0f) {
                    battle_cut_record->fade_6c = -1.0f;
                    actor->position_1c[0] = payload->start_04[0];
                    actor->position_1c[1] = payload->start_04[1];
                    actor->position_1c[2] = payload->start_04[2];
                    battle_cut_record->value_50 = 0.0f;
                    node->state_19 = 5;
                    payload->counter_86 = 0;
                    if (battle_cut_record->value_8e == -1) {
                        battle_character_start_action_motion(context, 2, -1);
                    } else {
                        battle_character_start_action_motion(context, 0x1D, battle_cut_record->value_8e);
                    }
                    battle_cut_record->value_82 = -1;
                }
            }
            payload->counter_86++;
            break;
        case 5:
            actor->position_1c[1] -= lbl_80348978;
            actor->scale_34[0] -= lbl_8034897C;
            actor->scale_34[1] -= lbl_8034897C;
            actor->scale_34[2] -= lbl_8034897C;
            payload->counter_86++;
            if (payload->counter_86 >= 10) {
                partner_record->matrix_1fc = 0;
                actor->position_1c[0] = payload->start_04[0];
                actor->position_1c[1] = payload->start_04[1];
                actor->position_1c[2] = payload->start_04[2];
                actor->scale_34[0] = lbl_803488E8;
                actor->scale_34[1] = lbl_803488E8;
                actor->scale_34[2] = lbl_803488E8;
                node->state_19 = 6;
                payload->counter_86 = 0;
            }
            break;
        default:
            actor->position_1c[0] = payload->start_04[0];
            actor->position_1c[1] = payload->start_04[1];
            actor->position_1c[2] = payload->start_04[2];
            battle_cut_record->value_82 = -1;
            break;
        }
        break;
    case 5:
        battle_cut_record->flags_7c |= 0x2000000u;
        battle_cut_record->fade_6c += lbl_803488E8 / (f32)payload->duration_80;
        if (battle_cut_record->fade_6c >= 0.0f) {
            battle_cut_record->fade_6c = 0.0f;
            node->state_19 = 6;
        }
        break;
    case 6:
        battle_cut_record->flags_7c |= 0x2000000u;
        battle_cut_record->value_40 -= lbl_80348980;
        if (battle_cut_record->value_40 <= 0.0f) {
            battle_cut_record->value_40 = 0.0f;
            node->state_19 = 7;
        }
        break;
    case 7:
        record->flags_f0 &= ~0x80000000;
        battle_slot_wait_bits &= ~(1 << battle_cut_record->index_90);
        if (payload->matrix_88 != 0) {
            arena_free_list0_clone(payload->matrix_88);
            payload->matrix_88 = 0;
        }
        battle_cut_record->active_04 = 0;
        node->flags_18 |= 0x40;
        break;
    }
}
