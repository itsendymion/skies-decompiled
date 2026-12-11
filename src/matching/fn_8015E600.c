typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

extern double __frsqrte(double);
extern int float_nan[];
extern int fdlibm_huge_value[];

#define NAN_VALUE (*(float *)float_nan)
#define HUGE_VALUE (*(float *)fdlibm_huge_value)

typedef struct ScriptActorStepMessage {
    u32 state_00;
    void *owner_04;
    s16 value_08;
    u8 pad_0A[2];
    s32 value_0C;
    u32 value_10;
} ScriptActorStepMessage;

typedef struct ScriptActorStepRecord {
    u32 kind_00;
    u32 id_04;
    u32 value_08;
    ScriptActorStepMessage *message_0C;
} ScriptActorStepRecord;

typedef struct ScriptActorStepTarget {
    u8 pad_000[0x1C];
    f32 value_1C;
    u8 pad_020[0x0C];
    u32 value_2C;
    u8 pad_030[8];
    f32 x_38;
    u8 pad_03C[4];
    f32 z_40;
    u8 pad_044[0x124];
    s16 value_168;
    u8 pad_16A[0x1A];
    u32 value_184;
} ScriptActorStepTarget;

typedef struct ScriptActorStepActor ScriptActorStepActor;

typedef struct ScriptActorStepState {
    u32 flags_00;
    u8 pad_004[4];
    ScriptActorStepTarget *target_08;
    s16 count_0C;
    u16 mode_0E;
    u8 pad_010[0x0A];
    s16 value_1A;
    u16 value_1C;
    u8 pad_01E[0x186];
    ScriptActorStepMessage *slots_1A4[0x2F];
    s32 (*handlers_260[1])(ScriptActorStepActor *actor, ScriptActorStepMessage *message);
    void (*update_264)(ScriptActorStepActor *actor, ScriptActorStepTarget *target);
    void (*finish_268)(ScriptActorStepActor *actor, ScriptActorStepMessage *message);
} ScriptActorStepState;

struct ScriptActorStepActor {
    u8 pad_000[0x1C];
    f32 value_1C;
    u8 pad_020[0x0C];
    u32 value_2C;
    u8 pad_030[0x14A];
    u16 id_17A;
    u8 pad_17C[0x5C];
    ScriptActorStepState *state_1D8;
    u8 pad_1DC[0x90];
    u8 busy_26C;
};

typedef struct ScriptActorStepKind {
    u32 value_00;
    s32 chain_04;
} ScriptActorStepKind;

typedef struct ScriptActorStepRuntime {
    u8 pad_00[0x88];
    u32 flags_88;
} ScriptActorStepRuntime;

typedef struct ScriptActorStepCamera {
    u8 pad_00[0x10];
    f32 x_10;
    u8 pad_14[4];
    f32 z_18;
} ScriptActorStepCamera;

typedef struct ScriptActorStepRoute {
    u8 pad_00[4];
    s32 route_id_04;
    u8 pad_08[0x18];
} ScriptActorStepRoute;

extern ScriptActorStepActor *player_actor;
extern ScriptActorStepRuntime event_flag_bits;
extern ScriptActorStepCamera live_camera;
extern ScriptActorStepRoute party_route;
extern const ScriptActorStepKind actor_message_table[];
extern const f32 lbl_8034AA44;
extern const f32 lbl_8034AA48;
extern const f32 lbl_8034AA78;

extern void attached_actor_pose(ScriptActorStepActor *actor);
extern ScriptActorStepRecord *field_record_find_lowest_from(u32 kind, u32 id, u32 minimum);
extern void actor_fade_step(ScriptActorStepActor *actor);
extern void actor_target_resolve_placement(ScriptActorStepActor *actor);
extern void actor_draw_attachments(ScriptActorStepTarget *target, ScriptActorStepState *state);
extern void *words_clear_block(void *destination, s32 size);
extern void script_task_destruct_detach(void *owner, ScriptActorStepActor *actor);

static inline double inline_sqrt(double value)
{
    if (value > 0.0) {
        double estimate = __frsqrte(value);
        estimate = .5 * estimate * (3.0 - estimate * estimate * value);
        estimate = .5 * estimate * (3.0 - estimate * estimate * value);
        estimate = .5 * estimate * (3.0 - estimate * estimate * value);
        estimate = .5 * estimate * (3.0 - estimate * estimate * value);
        return value * estimate;
    } else if (value == 0) {
        return 0;
    } else if (value) {
        return NAN_VALUE;
    }

    return HUGE_VALUE;
}

static inline u32 fn_8015E600_install(ScriptActorStepState *state, ScriptActorStepActor *actor, u32 id, s32 *kind_out)
{
    u32 count;
    ScriptActorStepMessage **slot;
    u32 index;
    ScriptActorStepMessage *message;
    ScriptActorStepRecord *record;
    s32 kind;

    index = count = 0;
    for (;;) {
        record = field_record_find_lowest_from(6, id, index);
        if (record == 0) {
            if (count != 0) {
                index = 1;
            }
            break;
        }
        message = record->message_0C;
        count++;
        index = (record->value_08 & 0xFFFF) + 1;
        if (message == 0) {
            continue;
        }
        kind = record->value_08 >> 16;
        *kind_out = kind;
        if (kind >= 0x2F) {
            continue;
        }
        if (kind == 2) {
            continue;
        }
        slot = &state->slots_1A4[kind];
        if (*slot != 0 && kind != 0xE) {
            (*slot)->state_00 = 2;
            script_task_destruct_detach((*slot)->owner_04, actor);
        }
        *slot = message;
        if (actor_message_table[kind].chain_04 == 0) {
            index = 1;
            break;
        }
    }
    return index;
}

s32 script_actor_step(ScriptActorStepActor *object)
{
    u32 index;
    ScriptActorStepMessage *message;
    ScriptActorStepState *state;
    s32 kind = 0x2F;
    u32 id;
    s32 missing = 0;
    ScriptActorStepActor *actor;
    ScriptActorStepRecord *record;
    ScriptActorStepTarget *target;
    u32 current;
    f32 dx;
    f32 dz;
    ScriptActorStepMessage **slot;

    actor = object;
    if (actor == 0) {
        return 0;
    }
    if (actor->state_1D8 == 0) {
        return 0;
    }
    attached_actor_pose(actor);
    state = actor->state_1D8;
    if (state->target_08 != 0) {
        if (!(state->flags_00 & 0x10)) {
            state->target_08->value_1C = actor->value_1C;
        }
        if (player_actor == actor) {
            if (event_flag_bits.flags_88 & 2) {
                target = state->target_08;
                dx = live_camera.x_10 - target->x_38;
                dz = live_camera.z_18 - target->z_40;
                if ((f32)inline_sqrt(dx * dx + dz * dz) <= lbl_8034AA78) {
                    state->mode_0E = 4;
                    state->target_08->value_1C = lbl_8034AA44;
                } else if (!(state->flags_00 & 0x100) && !(state->flags_00 & 8)) {
                    state->mode_0E = 4;
                    state->target_08->value_1C = lbl_8034AA48;
                }
            } else if (!(state->flags_00 & 0x100) && !(state->flags_00 & 8)) {
                state->mode_0E = 4;
                state->target_08->value_1C = lbl_8034AA48;
            }
        }
        state->target_08->value_184 = 0;
        state->target_08->value_2C = actor->value_2C;
        actor_draw_attachments(state->target_08, state);
        state->update_264(actor, state->target_08);
    } else {
        missing = 1;
    }

    {
        s32 in_special_range = 0;
        if (party_route.route_id_04 >= 500 && party_route.route_id_04 < 600) {
            in_special_range = 1;
        }
        in_special_range = in_special_range != 0;
        if (!in_special_range || actor->busy_26C == 0) {
            if (player_actor == actor) {
                id = 0xFFFF;
            } else {
                id = actor->id_17A;
            }
            index = fn_8015E600_install(state, actor, id, &kind);
            if (index != 0) {
                index = 0;
                for (;;) {
                    record = field_record_find_lowest_from(6, id, index);
                    if (record == 0) {
                        state->count_0C = 0;
                        break;
                    }
                    current = record->value_08 >> 16;
                    if (current == 0xD && state->count_0C != 0) {
                        state->count_0C = 0;
                        break;
                    }
                    message = record->message_0C;
                    index = (record->value_08 & 0xFFFF) + 1;
                    if (state->target_08 != 0 && message != 0) {
                        kind = current;
                        if (kind != 2) {
                            message->state_00 = 1;
                            state->target_08->value_168 = message->value_08;
                            state->value_1A = message->value_0C;
                            state->value_1C = message->value_10;
                            if (state->handlers_260[kind] != 0) {
                                if (state->handlers_260[kind](actor, message) == 0) {
                                    if (state->target_08 != 0) {
                                        state->target_08->value_168 = 0;
                                    }
                                    if (state->count_0C > 0) {
                                        state->count_0C--;
                                    }
                                    state->slots_1A4[kind] = 0;
                                    message->state_00 = 2;
                                    script_task_destruct_detach(message->owner_04, actor);
                                } else {
                                    state->count_0C++;
                                    if (state->target_08 != 0) {
                                        message->value_08 = state->target_08->value_168;
                                        message->value_0C = state->value_1A;
                                        message->value_10 = state->value_1C;
                                    }
                                }
                            }
                            if (actor_message_table[kind].chain_04 == 0) {
                                state->count_0C = 0;
                                break;
                            }
                        } else {
                            message->state_00 = 2;
                        }
                    } else if (current == 2) {
                        state->finish_268(actor, message);
                        message->state_00 = 2;
                        state->slots_1A4[2] = 0;
                        script_task_destruct_detach(message->owner_04, actor);
                        actor_draw_attachments(state->target_08, state);
                    } else if (current == 0xD) {
                        message->state_00 = 2;
                    }
                }
                words_clear_block(state->slots_1A4, 0xBC);
            }
        }
    }

    {
        s32 in_special_range = 0;
        if (party_route.route_id_04 >= 500 && party_route.route_id_04 < 600) {
            in_special_range = 1;
        }
        if ((in_special_range ? 1 : 0) == 0) {
            if ((state->flags_00 & 0x40) && player_actor != actor) {
                actor_target_resolve_placement(actor);
            }
            actor_fade_step(actor);
        }
    }

    if (kind == 0xD && missing == 0) {
        return 1;
    }
    if (state->target_08 == 0) {
        return 0;
    }
    return 1;
}
