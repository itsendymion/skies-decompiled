typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ScriptEntry { u32 packedOffset; char name[16]; } ScriptEntry;
typedef struct ScriptPair { s32 field_00; s32 field_04; } ScriptPair;
typedef struct ScriptGlobal {
    u8 * base;
    void * selected;
    u16 field_0008;
    u16 field_000A;
    u8 pad_000C[0xC];
    ScriptPair slots[0x100];
    u32 fallback;
    u8 pad_081C[0x4];
    ScriptEntry * entries;
    u32 entryCount;
    s32 handle;
    s32 field_082C;
    f32 field_0830;
    s32 field_0834;
    u8 pad_0838[0x10];
    u8 buffer_0848[0x400];
    u8 field_0C48;
    u8 field_0C49;
    u8 field_0C4A;
    u8 field_0C4B;
    u8 field_0C4C;
    u8 pad_0C4D[0xF];
    u32 field_0C5C;
    u8 pad_0C60[0x8];
    u32 field_0C68;
    u32 field_0C6C;
    u32 field_0C70;
    u32 field_0C74;
    u32 field_0C78;
    u32 field_0C7C;
    u32 field_0C80;
    u8 pad_0C84[0x828];
    u32 field_14AC;
    u32 field_14B0;
    u32 field_14B4;
    u32 field_14B8;
    u32 field_14BC;
    u32 field_14C0;
    u32 field_14C4;
    u8 pad_14C8[0xA4];
    u32 field_156C;
    u8 pad_1570[0x60];
    u32 field_15D0;
    u8 pad_15D4[0x2A0];
    u32 field_1874;
    u8 pad_1878[0x2];
    s16 field_187A;
} ScriptGlobal;
extern ScriptGlobal field_script_state;
extern u8 script_byte_variables[];
extern s32 active_pad_index;
extern const char script_start_entry_name[5];

extern void actor_pose_cache_clear(void);
extern void screen_transition_reset(void);
extern void event_flags_count_set(void);
extern s32 rumble_channel_available(s32 handle);
extern void rumble_stop_and_clear(s32 handle);
extern void script_camera_path_free(void);
extern s32 fn_8025EF88(const char *first, const char *second);
extern s32 script_command_parse(u32 **cursor, s32 continue_parsing);
extern s32 strlen(const char *string);
extern void *memset(void *destination, s32 value, u32 size);
extern void debug_print_compiled_out(const char *format, ...);
extern const char field_script_runtime_reset_message[];
extern const char script_loop_entry_name[5];

static inline void *FindEntry(const char *name)
{
    s32 nameLength;
    u32 index;

    if (name == 0) {
        return 0;
    }

    nameLength = strlen(name);
    for (index = 0; index < field_script_state.entryCount; index++) {
        if (fn_8025EF88(name, field_script_state.entries[index].name) == 0) {
            s32 entryLength = strlen(field_script_state.entries[index].name);

            if (entryLength == nameLength) {
                return field_script_state.base +
                       (field_script_state.entries[index].packedOffset &
                        0xFFFFFFFC);
            }
        }
    }

    return 0;
}

static inline u32 *SkipToMarker(u32 **cursor)
{
    u32 *position;

    for (;;) {
        position = *cursor;
        if (*position == 0xC && field_script_state.field_187A == 0) {
            break;
        }
        script_command_parse(cursor, 1);
    }
    return position;
}

void field_script_runtime_reset(void)
{
    void *resource;
    s32 i;
    s32 handle;

    actor_pose_cache_clear();
    screen_transition_reset();
    event_flags_count_set();

    field_script_state.field_0008 = 0;
    field_script_state.field_000A = 0;
    field_script_state.field_0C5C = 0;

    if (rumble_channel_available(active_pad_index) != 0) {
        handle = active_pad_index;
    } else {
        handle = -1;
    }
    field_script_state.handle = handle;

    if (rumble_channel_available(active_pad_index) != 0) {
        handle = active_pad_index;
    } else {
        handle = -1;
    }

    field_script_state.handle = handle;
    memset(field_script_state.buffer_0848, 0, 0x400);
    rumble_stop_and_clear(field_script_state.handle);

    field_script_state.field_0830 = field_script_state.field_082C = 0;
    field_script_state.field_0834 = 0;
    field_script_state.field_0C48 = 1;
    field_script_state.field_0C49 = 1;
    field_script_state.field_0C4C = 0;
    field_script_state.field_0C4B = 0;
    field_script_state.field_0C4A = 0;

    script_camera_path_free();

    field_script_state.field_0C80 = 0;
    field_script_state.field_0C7C = 0;
    field_script_state.field_0C78 = 0;
    field_script_state.field_0C74 = 0;
    field_script_state.field_0C70 = 0;
    field_script_state.field_0C6C = 0;
    field_script_state.field_0C68 = 0;
    field_script_state.field_14C4 = 0;
    field_script_state.field_14C0 = 0;
    field_script_state.field_14BC = 0;
    field_script_state.field_14B8 = 0;
    field_script_state.field_14B4 = 0;
    field_script_state.field_14B0 = 0;
    field_script_state.field_14AC = 0;
    field_script_state.field_156C = 0xFFFF;
    field_script_state.field_15D0 = 0xFFFE;
    script_byte_variables[0x11] = 0;

    resource = FindEntry(script_start_entry_name);
    if (resource == 0) {
        debug_print_compiled_out(field_script_runtime_reset_message);
    }

    for (i = 0; i < 0x100; i++) {
        field_script_state.slots[i].field_00 = 0;
        field_script_state.slots[i].field_04 = 0;
    }
    field_script_state.field_1874 = 0;
    field_script_state.selected = resource;

    resource = SkipToMarker((u32 **)&field_script_state.selected);
    field_script_state.selected = FindEntry(script_loop_entry_name) == 0
                                ? (void *)&field_script_state.fallback
                                : resource;
}
