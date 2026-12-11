typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct FieldScriptSceneTeardownScene {
    void *model_00;
    u8 pad_04[4];
    s16 cursor_08;
    s16 cursor_0A;
    u8 pad_0C[4];
    void *model_10;
    u8 pad_14[0x820 - 0x14];
    void *model_820;
    s32 state_824;
    u8 pad_828[0x1548 - 0x828];
    s32 level_1548;
    u8 pad_154C[0x18];
    s32 zero_1564;
    s32 zero_1568;
    s32 mask_156C;
    s32 zero_1570;
    s32 zero_1574;
    s32 zero_1578;
    u8 pad_157C[0x15D0 - 0x157C];
    s32 mask_15D0;
    u8 pad_15D4[0x191C - 0x15D4];
    s32 flag_191C;
} FieldScriptSceneTeardownScene;

typedef struct FieldScriptSceneTeardownRuntime {
    u8 pad_00[0x80];
    u32 flags_80;
    u32 flags_84;
    u32 flags_88;
    u8 pad_8C[0xE8 - 0x8C];
    s32 counters_E8[6];
} FieldScriptSceneTeardownRuntime;

typedef struct FieldScriptSceneTeardownState {
    u8 pad_00[0x80];
    u8 slots_80[128];
} FieldScriptSceneTeardownState;

typedef struct FieldScriptSceneTeardownGame {
    u8 pad_00[0x348];
    s16 level_348;
} FieldScriptSceneTeardownGame;

extern FieldScriptSceneTeardownScene field_script_state;
extern FieldScriptSceneTeardownRuntime event_flag_bits;
extern FieldScriptSceneTeardownState script_byte_variables;
extern FieldScriptSceneTeardownGame game_progress;
extern s32 field_left_for_stage;

extern void screen_transition_release_and_clear(void);
extern void script_rumble_state_reset(void);
extern void script_camera_path_free(void);
extern void arena_free_list0(void *model);

s32 field_script_scene_teardown(void)
{
    u32 i;
    u8 *slots;

    screen_transition_release_and_clear();
    script_rumble_state_reset();
    script_camera_path_free();
    field_script_state.flag_191C = 0;
    if (field_script_state.model_00 != 0) {
        arena_free_list0(field_script_state.model_00);
        field_script_state.model_00 = 0;
    }
    if (field_script_state.model_820 != 0) {
        arena_free_list0(field_script_state.model_820);
        field_script_state.model_820 = 0;
    }
    field_script_state.state_824 = 0;
    field_script_state.cursor_08 = 0;
    field_script_state.cursor_0A = 0;
    if (field_script_state.model_10 != 0) {
        arena_free_list0(field_script_state.model_10);
        field_script_state.model_10 = 0;
    }
    field_script_state.level_1548 = game_progress.level_348;
    if (field_left_for_stage != 0) {
        field_script_state.mask_156C = 0xFFFF;
        field_script_state.mask_15D0 = 0xFFFE;
        field_script_state.zero_1578 = 0;
        field_script_state.zero_1574 = 0;
        field_script_state.zero_1570 = 0;
        field_script_state.zero_1568 = 0;
        field_script_state.zero_1564 = 0;
        event_flag_bits.counters_E8[0] = 0;
        event_flag_bits.counters_E8[1] = 0;
        event_flag_bits.counters_E8[2] = 0;
        event_flag_bits.counters_E8[3] = 0;
        event_flag_bits.counters_E8[4] = 0;
        event_flag_bits.counters_E8[5] = 0;
        event_flag_bits.flags_80 &= 0xFFFFFFFD;
        event_flag_bits.flags_84 &= ~0x80000000;
        event_flag_bits.flags_88 &= 0xFFFFFFFE;
        event_flag_bits.flags_88 &= 0xFFFFFFFD;
        event_flag_bits.flags_88 &= ~0x80000000;
        event_flag_bits.flags_88 &= 0xFFFFFFFB;
        event_flag_bits.flags_88 &= 0xFFFFDFFF;
        event_flag_bits.flags_88 &= 0xFFFDFFFF;
        slots = script_byte_variables.slots_80;
        for (i = 0; i < 128; i++) {
            *slots++ = 0;
        }
    }
    return 1;
}
