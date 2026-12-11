typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ScriptRumbleAdvanceKey {
    u8 first_00;
    s8 second_01;
    u16 duration_02;
} ScriptRumbleAdvanceKey;

typedef struct ScriptRumbleAdvanceTarget {
    u8 pad_00[0x02];
    u8 first_02;
    u8 second_03;
} ScriptRumbleAdvanceTarget;

typedef struct ScriptRumbleAdvanceState {
    u8 pad_000[0x828];
    void *handle_828;
    s32 status_82C;
    u8 pad_830[0x08];
    u32 limit_838;
    u32 frame_83C;
    u8 pad_840[0x02];
    u16 step_842;
    u32 loops_844;
    u8 keys_848[0x400];
    ScriptRumbleAdvanceTarget target_C48;
} ScriptRumbleAdvanceState;

extern ScriptRumbleAdvanceState field_script_state;

extern void rumble_apply_packet(void *handle, ScriptRumbleAdvanceTarget *target);
extern void rumble_stop_and_clear(void *handle);

void script_rumble_advance(void)
{
    ScriptRumbleAdvanceState *state;
    u32 frame;
    u32 offset;
    u32 step;
    u8 *durations;
    u8 *seconds;

    state = &field_script_state;
    durations = state->keys_848 + 2;
    seconds = state->keys_848 + 1;
    step = state->step_842;
    offset = step * 4;
    state->target_C48.first_02 = state->keys_848[offset];
    state->target_C48.second_03 = seconds[offset];
    frame = ++state->frame_83C;
    if (frame % (*(u16 *)&durations[offset] + 1) != 0) {
        rumble_apply_packet(state->handle_828, &state->target_C48);
        return;
    }
    step++;
    state->step_842 = step;
    offset = (u16)step * 4;
    if (*(u16 *)&durations[offset] == 0) {
        if ((s8)seconds[offset] == 0) {
            state->step_842 = 0;
            rumble_apply_packet(state->handle_828, &state->target_C48);
            state->frame_83C = 0;
            return;
        }
        state->loops_844++;
        if (state->loops_844 >= state->limit_838) {
            rumble_stop_and_clear(state->handle_828);
            field_script_state.status_82C = 4;
            return;
        }
        state->step_842 = 0;
    }
    rumble_apply_packet(field_script_state.handle_828, &field_script_state.target_C48);
    state->frame_83C = 0;
}
