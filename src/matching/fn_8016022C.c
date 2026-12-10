typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn8016022CVector {
    f32 x;
    f32 y;
    f32 z;
} Fn8016022CVector;

typedef struct Fn8016022CEntry {
    Fn8016022CVector position_00;
    u8 pad_0C[0x0C];
    f32 duration_18;
    s32 selector_1C;
    s32 resource_20;
    f32 divisor_24;
    u8 pad_28[8];
} Fn8016022CEntry;

typedef struct Fn8016022CCandidate {
    u8 pad_00[0x20];
    Fn8016022CEntry *entries_20;
} Fn8016022CCandidate;

typedef struct Fn8016022CContext {
    u8 pad_00[8];
    void *owner_08;
    u8 pad_0C[0x0E];
    s16 index_1A;
    u8 pad_1C[4];
    void *target_20;
} Fn8016022CContext;

typedef struct Fn8016022CState {
    u8 pad_00[0x38];
    Fn8016022CVector position_38;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    u8 pad_50[0x18];
    u32 value_68;
    u8 pad_6C[4];
    u32 value_70;
    u8 pad_74[0x78];
    void *value_ec;
    u8 pad_f0[4];
    void *value_f4;
    u8 pad_f8[0x18];
    u32 output_110;
    u32 output_114;
    u32 output_118;
    u8 pad_11C[0xD0];
} Fn8016022CState;

typedef struct Fn8016022CObject {
    u8 pad_00[0x1D8];
    Fn8016022CContext *context_1D8;
} Fn8016022CObject;

typedef struct Fn8016022CGlobal {
    u8 pad_00[4];
    s32 value_04;
    signed char value_08;
} Fn8016022CGlobal;

__declspec(section ".sdata2") extern const f32 lbl_8034AA80;
__declspec(section ".sdata2") extern const f32 lbl_8034AA88;
__declspec(section ".sdata2") extern const f32 lbl_8034AA98;
__declspec(section ".sdata2") extern const f32 lbl_8034AA9C;
extern Fn8016022CGlobal party_route;

extern void *route_chain_list_word(Fn8016022CState *state, s32 selector);
extern void actor_route_animation_if_new(s32 selector, Fn8016022CState *state, f32 value);
extern s32 actor_path_has_points_left(Fn8016022CState *state, Fn8016022CCandidate *candidate);
extern void points_to_rotation_checked(Fn8016022CVector *first,
                        Fn8016022CVector *second,
                        Fn8016022CVector *output);
extern s32 rotation_max_difference_steps(u32 *first, Fn8016022CVector *second);
extern void angle_step_minimum(Fn8016022CState *state,
                        void *value,
                        s32 mode,
                        void *target);
extern f32 math_signed_sqrt(double value);

void actor_start_path_move(Fn8016022CObject *object, Fn8016022CCandidate *candidate) {
    Fn8016022CContext *context = object->context_1D8;
    Fn8016022CState *state = context->owner_08;
    Fn8016022CEntry *entry = candidate->entries_20 + context->index_1A;
    f32 divisor;
    f32 scale;
    s32 value;

    if (object == 0) {
        return;
    }

    if (lbl_8034AA98 == entry->divisor_24) {
        divisor = lbl_8034AA88;
    } else {
        divisor = entry->divisor_24;
    }
    if (lbl_8034AA80 != divisor) {
        divisor = lbl_8034AA88 / divisor;
    }

    if (entry->selector_1C == 0x7FFFFFFF) {
        actor_route_animation_if_new(0xFF, state, divisor);
    } else {
        actor_route_animation_if_new(entry->selector_1C, state, divisor);
    }

    if (entry->resource_20 == 0x7FFFFFFF) {
        state->value_f4 = state->value_ec;
        state->value_ec = 0;
    } else {
        void *resource = route_chain_list_word(state, entry->resource_20);
        if (resource != state->value_ec) {
            state->value_f4 = state->value_ec;
            state->value_ec = resource;
        }
    }

    if (actor_path_has_points_left(state, candidate) == 0) {
        angle_step_minimum(state, &state->value_44, 1, &context->target_20);
        return;
    }

    {
        Fn8016022CVector position;

        position.x = entry->position_00.x;
        position.y = entry->position_00.y;
        position.z = entry->position_00.z;
        if (lbl_8034AA9C == position.y) {
            position.y = state->position_38.y;
        }
        points_to_rotation_checked(&state->position_38,
                    &position,
                    (Fn8016022CVector *)&state->output_110);
    }

    if (party_route.value_04 != 0x1C || party_route.value_08 != 0x62) {
        state->output_110 = state->value_44;
        state->output_118 = state->value_4C;
        state->value_70 = 0;
        state->value_68 = 0;
    }

    scale = math_signed_sqrt(entry->duration_18);
    value = rotation_max_difference_steps(&state->value_44,
                        (Fn8016022CVector *)&state->output_110);
    value = (s32)((f32)value / scale);
    angle_step_minimum(state,
                &state->output_110,
                value,
                &context->target_20);
}
