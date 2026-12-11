typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptRumbleStateResetGlobal {
    u8 pad_0000[0x828];
    s32 handle;
    s32 field_082C;
    f32 field_0830;
    s32 field_0834;
    u8 pad_0838[0x10];
    u8 buffer_0848[0x400];
    u8 enabled_0C48;
    u8 enabled_0C49;
    u8 field_0C4A;
    u8 field_0C4B;
    u8 field_0C4C;
} ScriptRumbleStateResetGlobal;

extern ScriptRumbleStateResetGlobal field_script_state;
extern s32 active_pad_index;
extern s32 rumble_channel_available(s32 handle);
extern void rumble_stop_and_clear(s32 handle);
extern void *memset(void *destination, s32 value, u32 size);

void script_rumble_state_reset(void)
{
    ScriptRumbleStateResetGlobal *global;
    s32 handle;

    if (rumble_channel_available(active_pad_index) != 0) {
        handle = active_pad_index;
    } else {
        handle = -1;
    }
    global = &field_script_state;
    global->handle = handle;
    memset(global->buffer_0848, 0, 0x400);
    rumble_stop_and_clear(global->handle);
    field_script_state.field_0830 = field_script_state.field_082C = 0;
    field_script_state.field_0834 = 0;
    field_script_state.enabled_0C48 = 1;
    field_script_state.enabled_0C49 = 1;
    field_script_state.field_0C4C = 0;
    field_script_state.field_0C4B = 0;
    field_script_state.field_0C4A = 0;
}
