typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ScriptCmdSwitchAnimationState ScriptCmdSwitchAnimationState;
typedef struct ScriptCmdSwitchAnimationContainer ScriptCmdSwitchAnimationContainer;
typedef struct ScriptCmdSwitchAnimationObject ScriptCmdSwitchAnimationObject;
typedef struct ScriptCmdSwitchAnimationDescriptor ScriptCmdSwitchAnimationDescriptor;

struct ScriptCmdSwitchAnimationState {
    u8 pad_000[0xE8];
    void *current_E8;
    void *current_EC;
    void *previous_F0;
    void *previous_F4;
    u8 pad_0F8[0x172 - 0xF8];
    u16 field_172;
    u8 pad_174[0x18C - 0x174];
    f32 field_18C;
    f32 field_190;
    u8 pad_194[4];
    u32 changed_198;
    u32 flag_19C;
    f32 field_1A0;
    f32 field_1A4;
    f32 field_1A8;
};

struct ScriptCmdSwitchAnimationContainer {
    u8 pad_00[8];
    ScriptCmdSwitchAnimationState *state_08;
    u8 pad_0C[0x90 - 0x0C];
    void *field_90;
};

struct ScriptCmdSwitchAnimationObject {
    u8 pad_000[0x1D8];
    ScriptCmdSwitchAnimationContainer *container_1D8;
};

struct ScriptCmdSwitchAnimationDescriptor {
    u8 pad_00[0x1C];
    u32 field_1C;
    s32 field_20;
    f32 field_24;
};

extern const f32 lbl_8034AA80;
extern const f32 lbl_8034AA88;
extern const f32 lbl_8034AA98;
extern s32 actor_route_animation(s32 index, ScriptCmdSwitchAnimationState *state, f32 value);
extern void *route_chain_list_word(ScriptCmdSwitchAnimationState *state, s32 index);

s32 script_cmd_switch_animation(ScriptCmdSwitchAnimationObject *object, ScriptCmdSwitchAnimationDescriptor *descriptor) {
    ScriptCmdSwitchAnimationState *state;
    ScriptCmdSwitchAnimationContainer *container;
    f32 value;
    s32 index;

    container = object->container_1D8;
    state = container->state_08;
    value = descriptor->field_24;
    if (lbl_8034AA98 == value) {
        value = lbl_8034AA88;
    }
    if (lbl_8034AA80 == value) {
        return 0;
    }

    value = lbl_8034AA88 / value;
    state->field_172 = (u16)(descriptor->field_1C == (s32)0x7FFFFFFF ? 0 : descriptor->field_1C);
    if (descriptor->field_1C == 0xFFFFFFFFU) {
        state->previous_F0 = state->current_E8;
        state->field_1A0 = state->field_18C;
        state->current_E8 = 0;
        state->field_18C = lbl_8034AA80;
        state->field_190 = lbl_8034AA80;
        state->flag_19C = 1;
        state->changed_198 = 1;
        state->field_172 = 0;
        return 0;
    } else if (actor_route_animation(state->field_172, state, value) == 0) {
        state->field_190 = lbl_8034AA80;
        return 0;
    }

    index = descriptor->field_20;
    if (index == (s32)0x7FFFFFFF) {
        state->previous_F4 = state->current_EC;
        state->current_EC = 0;
    } else {
        void *current = route_chain_list_word(state, index);
        if (current != state->current_EC) {
            state->previous_F4 = state->current_EC;
            state->current_EC = current;
        }
    }
    container->field_90 = state->current_E8;
    return 0;
}
