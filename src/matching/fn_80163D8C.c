typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptCmdMoveCurveAnimatingVector {
    f32 x;
    f32 y;
    f32 z;
} ScriptCmdMoveCurveAnimatingVector;

typedef struct ScriptCmdMoveCurveAnimatingRoute {
    u32 pad_00;
    u32 count_04;
} ScriptCmdMoveCurveAnimatingRoute;

typedef struct ScriptCmdMoveCurveAnimatingEntry {
    ScriptCmdMoveCurveAnimatingVector position_00;
    u8 pad_0C[0x0C];
    f32 duration_18;
    u32 selector_1C;
    u32 resource_20;
    f32 divisor_24;
    u32 collision_28;
    void *gate_2C;
} ScriptCmdMoveCurveAnimatingEntry;

typedef struct ScriptCmdMoveCurveAnimatingCurve {
    u8 pad_00C[0x0C];
    ScriptCmdMoveCurveAnimatingVector **positions_0C;
} ScriptCmdMoveCurveAnimatingCurve;

typedef struct ScriptCmdMoveCurveAnimatingCandidate {
    u8 pad_00[0x1C];
    s32 count_1C;
    ScriptCmdMoveCurveAnimatingEntry *entries_20;
    ScriptCmdMoveCurveAnimatingCurve *curve_24;
} ScriptCmdMoveCurveAnimatingCandidate;

typedef struct ScriptCmdMoveCurveAnimatingGroundQuery {
    ScriptCmdMoveCurveAnimatingVector position_00;
    f32 value_0C;
    s16 valid_10;
    u8 pad_12[6];
} ScriptCmdMoveCurveAnimatingGroundQuery;

typedef struct ScriptCmdMoveCurveAnimatingState {
    u8 pad_000[0x38];
    ScriptCmdMoveCurveAnimatingVector position_038;
    s32 rotation_044[3];
    u8 pad_050[0x98];
    ScriptCmdMoveCurveAnimatingRoute *route_0E8;
    ScriptCmdMoveCurveAnimatingRoute *resource_0EC;
    ScriptCmdMoveCurveAnimatingRoute *previous_0F0;
    ScriptCmdMoveCurveAnimatingRoute *previous_resource_0F4;
    u8 pad_0F8[0x0C];
    ScriptCmdMoveCurveAnimatingVector target_104;
    s32 output_rotation_110[3];
    u8 pad_11C[0x4C];
    s16 mode_168;
    u8 pad_16A[0x22];
    f32 route_position_18C;
    f32 route_step_190;
    u8 pad_194[4];
    u32 changed_198;
    u32 reset_19C;
    f32 previous_position_1A0;
    f32 value_1A4;
    f32 value_1A8;
    u8 pad_1AC[0x0C];
    void *collision_1B8;
    void *child_1BC;
    u8 pad_1C0[0x8C];
    ScriptCmdMoveCurveAnimatingVector saved_24C;
} ScriptCmdMoveCurveAnimatingState;

typedef struct ScriptCmdMoveCurveAnimatingOwner {
    u8 pad_000[8];
    ScriptCmdMoveCurveAnimatingState *state_008;
    u8 pad_00C[0x0E];
    s16 time_01A;
    u16 entry_01C;
    u8 pad_01E[0x72];
    void *fallback_090;
    u8 pad_094[0xE4];
    s32 state_178;
} ScriptCmdMoveCurveAnimatingOwner;

typedef struct ScriptCmdMoveCurveAnimatingSelf {
    u8 pad_000[0x1D8];
    ScriptCmdMoveCurveAnimatingOwner *owner_1D8;
} ScriptCmdMoveCurveAnimatingSelf;

extern const f32 lbl_8034AA88;
extern const f32 lbl_8034AA98;
extern const f32 lbl_8034AAAC;
extern const f32 lbl_8034AADC;

extern s32 keyed_path_sample(ScriptCmdMoveCurveAnimatingCurve *curve, s32 time, ScriptCmdMoveCurveAnimatingVector *output);
extern void actor_route_animation_if_new(s32 selector, ScriptCmdMoveCurveAnimatingState *state, f32 divisor);
extern ScriptCmdMoveCurveAnimatingRoute *route_chain_list_word(ScriptCmdMoveCurveAnimatingState *state, s32 selector);
extern void actor_snap_to_named_floor(ScriptCmdMoveCurveAnimatingState *state, u32 selector);
extern void actor_switch_animation(void *field, ScriptCmdMoveCurveAnimatingState *state, f32 current, f32 delta);
extern void actor_copy_motion_state(ScriptCmdMoveCurveAnimatingSelf *self, ScriptCmdMoveCurveAnimatingState *state);
extern void actor_sync_collision_list(ScriptCmdMoveCurveAnimatingState *state);
extern void collision_list_update_world(void *child);
extern s32 ground_floor_position(ScriptCmdMoveCurveAnimatingVector *position, void *collision);
extern s32 ground_heights_below(u32 selector, ScriptCmdMoveCurveAnimatingGroundQuery *query, s32 count);
extern void points_to_rotation(ScriptCmdMoveCurveAnimatingVector *first, ScriptCmdMoveCurveAnimatingVector *second, s32 output[3]);

static inline s32 fn_80163D8CSetInitialRoute(ScriptCmdMoveCurveAnimatingState *state, ScriptCmdMoveCurveAnimatingCandidate *candidate)
{
    ScriptCmdMoveCurveAnimatingEntry *entry;
    s32 initial_kind;
    f32 initial_value;
    f32 raw_divisor;
    f32 divisor;

    entry = candidate->entries_20;
    initial_value = entry->duration_18;
    raw_divisor = entry->divisor_24;
    initial_kind = (s32)initial_value;
    if (lbl_8034AA98 == raw_divisor) {
        raw_divisor = lbl_8034AA88;
    }
    divisor = raw_divisor;
    if (0.0f != raw_divisor) {
        divisor = lbl_8034AA88 / raw_divisor;
    }

    if (entry->selector_1C == -1) {
        state->previous_0F0 = state->route_0E8;
        state->previous_position_1A0 = state->route_position_18C;
        state->route_0E8 = 0;
        state->route_position_18C = 0.0f;
        state->route_step_190 = 0.0f;
        state->reset_19C = 1;
        state->changed_198 = 1;
    } else if (entry->selector_1C == 0x7FFFFFFF) {
        actor_route_animation_if_new(0xFF, state, divisor);
    } else {
        actor_route_animation_if_new(entry->selector_1C, state, divisor);
    }

    entry = candidate->entries_20;
    if (entry->resource_20 == 0x7FFFFFFF) {
        state->previous_0F0 = state->route_0E8;
        state->route_0E8 = 0;
    } else {
        ScriptCmdMoveCurveAnimatingRoute *route = route_chain_list_word(state, entry->resource_20);
        if (route != state->route_0E8) {
            state->previous_0F0 = state->route_0E8;
            state->route_0E8 = route;
        }
    }

    return initial_kind;
}

static inline void fn_80163D8CSetIndexedRoute(ScriptCmdMoveCurveAnimatingState *state, ScriptCmdMoveCurveAnimatingCandidate *candidate,
                                              s32 index)
{
    ScriptCmdMoveCurveAnimatingEntry *entry;
    f32 divisor;

    if (lbl_8034AA98 == candidate->entries_20[index].divisor_24) {
        divisor = lbl_8034AA88;
    } else {
        divisor = candidate->entries_20[index].divisor_24;
    }
    if (0.0f != divisor) {
        divisor = lbl_8034AA88 / divisor;
    }

    entry = &candidate->entries_20[index];
    if (entry->selector_1C == -1) {
        state->previous_0F0 = state->route_0E8;
        state->previous_position_1A0 = state->route_position_18C;
        state->route_0E8 = 0;
        state->route_position_18C = 0.0f;
        state->route_step_190 = 0.0f;
        state->reset_19C = 1;
        state->changed_198 = 1;
    } else if (entry->selector_1C == 0x7FFFFFFF) {
        actor_route_animation_if_new(0xFF, state, divisor);
    } else {
        actor_route_animation_if_new(entry->selector_1C, state, divisor);
    }

    entry = &candidate->entries_20[index];
    if (entry->resource_20 == 0x7FFFFFFF) {
        state->previous_resource_0F4 = state->resource_0EC;
        state->resource_0EC = 0;
    } else {
        ScriptCmdMoveCurveAnimatingRoute *route = route_chain_list_word(state, entry->resource_20);
        if (route != state->resource_0EC) {
            state->previous_resource_0F4 = state->resource_0EC;
            state->resource_0EC = route;
        }
    }

    entry = &candidate->entries_20[index];
    if (entry->collision_28 != 0x7FFFFFFF && entry->collision_28 != -1) {
        actor_snap_to_named_floor(state, entry->collision_28);
    }
}

static inline void fn_80163D8CGround(ScriptCmdMoveCurveAnimatingState *state, f32 fallback, ScriptCmdMoveCurveAnimatingGroundQuery *query)
{
    if (state->collision_1B8 != 0) {
        if (ground_floor_position(&state->position_038, state->collision_1B8) == 0) {
            state->position_038.y = fallback;
        }
    } else {
        query->position_00.x = state->position_038.x;
        query->position_00.y = state->position_038.y;
        query->position_00.z = state->position_038.z;
        if (ground_heights_below(0xFFFF, query, 1) != 0) {
            if (query->valid_10 != 0) {
                state->position_038.y = query->value_0C;
            } else {
                state->position_038.y = fallback;
            }
        }
    }
}

static inline s32 fn_80163D8C_owner_busy(ScriptCmdMoveCurveAnimatingOwner *owner)
{
    return (owner->state_178 == 1 || owner->state_178 == 3) != 0;
}

s32 script_cmd_move_curve_animating(ScriptCmdMoveCurveAnimatingSelf *self, ScriptCmdMoveCurveAnimatingCandidate *candidate)
{
    ScriptCmdMoveCurveAnimatingOwner *owner;
    ScriptCmdMoveCurveAnimatingEntry *entry;
    s32 active;
    s32 initial_kind;
    s32 index;
    ScriptCmdMoveCurveAnimatingState *state;
    f32 initial_value;
    f32 raw_divisor;
    f32 divisor;
    f32 previous_y;
    ScriptCmdMoveCurveAnimatingGroundQuery movement_query;
    ScriptCmdMoveCurveAnimatingGroundQuery entry_query;
    s32 movement_rotation[3];
    s32 entry_rotation[3];
    ScriptCmdMoveCurveAnimatingVector entry_position;

    state = self->owner_1D8->state_008;
    owner = self->owner_1D8;
    active = owner == 0 ? 0 : fn_80163D8C_owner_busy(owner);
    if (active != 0) {
        return 0;
    }

    switch (state->mode_168) {
    case 0:
        owner->entry_01C = 0;
        owner->time_01A = 0;
        entry = candidate->entries_20;
        initial_value = entry->duration_18;
        raw_divisor = entry->divisor_24;
        initial_kind = (s32)initial_value;
        if (lbl_8034AA98 == raw_divisor) {
            raw_divisor = lbl_8034AA88;
        }
        divisor = raw_divisor;
        if (0.0f != raw_divisor) {
            divisor = lbl_8034AA88 / raw_divisor;
        }

        if (entry->selector_1C == -1) {
            state->previous_0F0 = state->route_0E8;
            state->previous_position_1A0 = state->route_position_18C;
            state->route_0E8 = 0;
            state->route_position_18C = 0.0f;
            state->route_step_190 = 0.0f;
            state->reset_19C = 1;
            state->changed_198 = 1;
        } else if (entry->selector_1C == 0x7FFFFFFF) {
            actor_route_animation_if_new(0xFF, state, divisor);
        } else {
            actor_route_animation_if_new(entry->selector_1C, state, divisor);
        }

        entry = candidate->entries_20;
        if (entry->resource_20 == 0x7FFFFFFF) {
            state->previous_resource_0F4 = state->resource_0EC;
            state->resource_0EC = 0;
        } else {
            ScriptCmdMoveCurveAnimatingRoute *route = route_chain_list_word(state, entry->resource_20);
            if (route != state->resource_0EC) {
                state->previous_resource_0F4 = state->resource_0EC;
                state->resource_0EC = route;
            }
        }
        if (initial_kind == 0 || initial_kind == 1) {
            state->position_038.x = candidate->entries_20->position_00.x;
            state->position_038.z = candidate->entries_20->position_00.z;
        }
        entry = candidate->entries_20;
        if (entry->collision_28 != 0x7FFFFFFF && entry->collision_28 != -1) {
            actor_snap_to_named_floor(state, entry->collision_28);
        }
        state->saved_24C.x = state->position_038.x;
        state->saved_24C.y = state->position_038.y;
        state->saved_24C.z = state->position_038.z;
        if (state->child_1BC != 0) {
            collision_list_update_world(state->child_1BC);
        }
        state->mode_168 = 1;
    case 1:
        previous_y = state->position_038.y;
        state->target_104.x = state->position_038.x;
        state->target_104.y = state->position_038.y;
        state->target_104.z = state->position_038.z;
        state->output_rotation_110[0] = state->rotation_044[0];
        state->output_rotation_110[1] = state->rotation_044[1];
        state->output_rotation_110[2] = state->rotation_044[2];

        index = keyed_path_sample(candidate->curve_24, owner->time_01A, &state->position_038);
        if (index == -1) {
            state->position_038.x = candidate->entries_20[candidate->count_1C - 1].position_00.x;
            if (candidate->entries_20[candidate->count_1C - 1].position_00.y != 1.1754943508222875e-38f) {
                state->position_038.y = candidate->entries_20[candidate->count_1C - 1].position_00.y;
            }
            state->position_038.z = candidate->entries_20[candidate->count_1C - 1].position_00.z;
            actor_sync_collision_list(state);
            if (candidate->entries_20[candidate->count_1C - 1].collision_28 != 0x7FFFFFFF &&
                candidate->entries_20[candidate->count_1C - 1].collision_28 != 0xFFFFFFFFU) {
                actor_snap_to_named_floor(state, candidate->entries_20[candidate->count_1C - 1].collision_28);
            }
            if (owner->fallback_090 == 0) {
                state->route_step_190 = 0.0f;
            } else {
                actor_switch_animation(owner->fallback_090, state, state->route_step_190, lbl_8034AADC);
            }
            actor_copy_motion_state(self, state);
            return 0;
        }

        if (index != owner->entry_01C) {
            if (lbl_8034AA98 == candidate->entries_20[index].divisor_24) {
                divisor = lbl_8034AA88;
            } else {
                divisor = candidate->entries_20[index].divisor_24;
            }
            if (0.0f != divisor) {
                divisor = lbl_8034AA88 / divisor;
            }

            entry = &candidate->entries_20[index];
            if (entry->selector_1C == -1) {
                state->previous_0F0 = state->route_0E8;
                state->previous_position_1A0 = state->route_position_18C;
                state->route_0E8 = 0;
                state->route_position_18C = 0.0f;
                state->route_step_190 = 0.0f;
                state->reset_19C = 1;
                state->changed_198 = 1;
            } else if (entry->selector_1C == 0x7FFFFFFF) {
                actor_route_animation_if_new(0xFF, state, divisor);
            } else {
                actor_route_animation_if_new(entry->selector_1C, state, divisor);
            }

            entry = &candidate->entries_20[index];
            if (entry->resource_20 == 0x7FFFFFFF) {
                state->previous_resource_0F4 = state->resource_0EC;
                state->resource_0EC = 0;
            } else {
                ScriptCmdMoveCurveAnimatingRoute *route = route_chain_list_word(state, entry->resource_20);
                if (route != state->resource_0EC) {
                    state->previous_resource_0F4 = state->resource_0EC;
                    state->resource_0EC = route;
                }
            }

            entry = &candidate->entries_20[index];
            if (entry->collision_28 != 0x7FFFFFFF && entry->collision_28 != -1) {
                actor_snap_to_named_floor(state, entry->collision_28);
            }
            owner->entry_01C = index;
        }

        entry = &candidate->entries_20[index];

        if (entry->position_00.y == 1.1754943508222875e-38f && entry->collision_28 != -1) {
            fn_80163D8CGround(state, previous_y, &movement_query);
        }

        if (owner->time_01A != 0) {
            points_to_rotation(&state->saved_24C, &state->position_038, movement_rotation);
            state->rotation_044[1] = movement_rotation[1];
        } else {
            entry_position.x = candidate->curve_24->positions_0C[index + 1]->x;
            entry_position.y = candidate->curve_24->positions_0C[index + 1]->y;
            entry_position.z = candidate->curve_24->positions_0C[index + 1]->z;
            if (1.1754943508222875e-38f == candidate->curve_24->positions_0C[index]->y) {
                if (state->collision_1B8 != 0) {
                    if (ground_floor_position(&state->position_038, state->collision_1B8) == 0) {
                        entry_position.y = previous_y;
                    }
                } else {
                    entry_query.position_00.x = state->position_038.x;
                    entry_query.position_00.y = state->position_038.y;
                    entry_query.position_00.z = state->position_038.z;
                    if (ground_heights_below(0xFFFF, &entry_query, 1) != 0) {
                        if (entry_query.valid_10 != 0) {
                            entry_position.y = entry_query.value_0C;
                        } else {
                            entry_position.y = previous_y;
                        }
                    }
                }
            }
            points_to_rotation(&state->position_038, &entry_position, entry_rotation);
            state->rotation_044[1] = entry_rotation[1];
        }

        actor_sync_collision_list(state);
        owner->time_01A++;
        state->saved_24C.x = state->position_038.x;
        state->saved_24C.y = state->position_038.y;
        state->saved_24C.z = state->position_038.z;

        entry = &candidate->entries_20[index];
        if (entry->gate_2C == 0) {
            if (0.0f < state->route_step_190) {
                if (state->route_position_18C >= (f32)state->route_0E8->count_04 - lbl_8034AAAC) {
                    if (owner->fallback_090 == 0) {
                        state->route_step_190 = 0.0f;
                    } else {
                        state->route_0E8 = owner->fallback_090;
                    }
                } else if (state->route_position_18C + state->route_step_190 >
                           (f32)state->route_0E8->count_04 - lbl_8034AA88) {
                    entry->selector_1C = 0x7FFFFFFE;
                }
            } else if (state->route_position_18C < (f32)__fabs(state->route_step_190)) {
                if (state->route_position_18C != 0.0f) {
                    entry->selector_1C = 0x7FFFFFFF;
                } else if (owner->fallback_090 == 0) {
                    state->route_step_190 = 0.0f;
                } else {
                    state->route_0E8 = owner->fallback_090;
                }
            } else if (state->route_position_18C + state->route_step_190 < 0.0f) {
                entry->selector_1C = 0x7FFFFFFF;
            }
        }
        break;
    default:
        break;
    }

    actor_copy_motion_state(self, state);
    return 1;
}
