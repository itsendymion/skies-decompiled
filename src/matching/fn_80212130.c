typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef struct Vec3 {
    f32 x, y, z;
} Vec3;
typedef struct Record {
    s32 active, flags;
    u32 field08;
    void *link;
    s16 index;
    u16 field12;
    u32 field14, type;
    u32 *cursor;
    u32 resource, identifier, resource2, field2c;
    void *object;
} Record;
typedef struct Pending {
    s32 ticks;
    u32 *cursor;
} Pending;
typedef struct Entry {
    u32 offset;
    char name[16];
} Entry;
typedef struct Global {
    u8 *base;
    u32 *cursor;
    s16 field08, count;
    u32 field0c;
    Record *records;
    Pending *pending;
    u8 pad18[0x808];
    Entry *entries;
    u32 entryCount;
    s32 handle, mode;
    f32 amount;
    s32 integer;
    u8 pad838[0x410];
    u8 enabled0, enabled1, modeByte, timer, extra;
    u8 padc4d[0xb53];
    u32 packed0, packed1;
    u8 pad17a8[0xd2];
    s16 wait;
    u8 pad187c[0x80];
    Vec3 position;
    u8 context[8];
    s32 sceneValue;
} Global;
typedef struct Descriptor {
    s32 flags;
    u16 kind, field06;
    s16 (*decode)(s32, Record *);
} Descriptor;
typedef struct SceneInput {
    s16 id, type;
    u8 pad04[0x24];
    s32 field28;
    f32 value;
    u8 pad30[0x10];
} SceneInput;
extern Global field_script_state;
extern Descriptor script_opcode_table[];
extern s32 field_menu_open, save_requested, reset_in_progress, active_pad_index;
extern struct {
    u8 pad[0x88];
    u32 flags;
} event_flag_bits;
extern struct {
    u8 pad[0x4e];
    u8 bytes[8];
} script_byte_variables;
extern struct {
    u8 pad[0x50];
    f32 value;
} live_camera;
extern const f32 lbl_8034C2DC, lbl_8034C2F8, lbl_8034C2FC;
__declspec(section ".sdata2") extern const char script_loop_entry_name[];
extern const char script_record_free_message[];
extern s32 strlen(const char *);
extern s32 fn_8025EF88(const char *, const char *);
extern void script_camera_path_advance(void);
extern s32 script_command_parse(u32 **, s32);
extern void field_record_remove(u32, u32, u32);
extern void arena_free_list0(void *);
extern void debug_print_compiled_out(const char *, ...);
extern s32 rumble_channel_available(s32);
extern void rumble_apply_packet(s32, void *);
extern void rumble_stop_and_clear(s32);
extern void script_rumble_advance(void);
extern void script_light_tracks_step(void);
extern s32 camera_kind_current(void);
extern s32 camera_submit_request(Vec3 *, void *, const SceneInput *);
static inline u32 *FindEntry(const char *name)
{
    s32 nameLength;
    u32 byteOffset;
    u32 index;
    if (name == 0)
        return 0;
    nameLength = strlen(name);
    index = 0;
    byteOffset = index;
    while (index < field_script_state.entryCount) {
        if (fn_8025EF88(name, (char *)field_script_state.entries + byteOffset + 4) == 0) {
            s32 entryLength = strlen((char *)field_script_state.entries + byteOffset + 4);
            if (entryLength == nameLength)
                return (u32 *)(field_script_state.base + (field_script_state.entries[index].offset & 0xfffffffc));
        }
        byteOffset += sizeof(Entry);
        index++;
    }
    return 0;
}
static inline void RemoveRecord(u16 index)
{
    if (index < 0x100) {
        Record *record = &field_script_state.records[index];
        if (record->resource != 0 || record->resource2 != 0) {
            field_record_remove(record->resource, record->identifier, record->resource2);
            record->resource2 = 0;
            record->resource = 0;
        }
        record->active = 0;
        if (record->object != 0) {
            arena_free_list0(record->object);
            record->object = 0;
        }
        if (field_script_state.count >= 1)
            field_script_state.count--;
    } else
        debug_print_compiled_out(script_record_free_message, index);
}
static inline void AdvanceIfReady(u32 **cursor)
{
    Record *record = field_script_state.records;
    s32 i;
    for (i = 0; i < 0x180; record++, i++) {
        if (record->flags == 0 && record->active != 0)
            return;
    }
    script_command_parse(cursor, 0);
}
static inline s32 IsDefaultScene(s32 scene)
{
    s32 result = 1;
    if (!((u8)(scene + 1) <= 1))
        result = 0;
    return result;
}
static inline s32 CurrentHandle(void)
{
    s32 result = rumble_channel_available(active_pad_index);
    s32 output = -1;
    if (result != 0)
        output = active_pad_index;
    return output;
}
static inline void DecodeRecords(void)
{
    s32 i;
    for (i = 0; i < 0x180; i++) {
        Record *record = &field_script_state.records[i];
        if (record->active != 0 && script_opcode_table[record->type].decode(2, record) == 0)
            RemoveRecord((u16)i);
    }
}
static inline void TickPending(void)
{
    s32 i;
    u32 offset;
    for (i = 0, offset = 0; i < 0x180; i++, offset += sizeof(Pending)) {
        if (((Pending *)((u8 *)field_script_state.pending + offset))->cursor != 0) {
            if (((Pending *)((u8 *)field_script_state.pending + offset))->ticks == 0) {
                script_command_parse((u32 **)((u8 *)field_script_state.pending + offset + 4), 1);
                ((Pending *)((u8 *)field_script_state.pending + offset))->cursor = 0;
            }
            ((Pending *)((u8 *)field_script_state.pending + offset))->ticks--;
        }
    }
}
void field_script_runtime_tick(void)
{
    u32 *entry;
    SceneInput input;
    if (field_menu_open == 1 || save_requested == 1 || reset_in_progress == 1)
        return;
    script_camera_path_advance();
    if (*field_script_state.cursor == 12 && field_script_state.wait == 0) {
        entry = FindEntry(script_loop_entry_name);
        if (entry != 0)
            field_script_state.cursor = entry;
    }
    AdvanceIfReady(&field_script_state.cursor);
    TickPending();
    DecodeRecords();
    field_script_state.handle = CurrentHandle();
    if (event_flag_bits.flags & 0x10) {
        switch (field_script_state.mode) {
        case 0:
            break;
        case 1:
            if (field_script_state.amount < lbl_8034C2F8)
                field_script_state.modeByte *= -1;
            else
                field_script_state.modeByte = (s32)field_script_state.amount;
            rumble_apply_packet(field_script_state.handle, &field_script_state.enabled0);
            break;
        case 2:
            if ((f32)field_script_state.integer <= lbl_8034C2DC)
                field_script_state.mode = 4;
            else {
                field_script_state.amount -= field_script_state.amount * (lbl_8034C2F8 / (f32)field_script_state.integer);
                field_script_state.modeByte = (s32)field_script_state.amount;
                rumble_apply_packet(field_script_state.handle, &field_script_state.enabled0);
                if (field_script_state.amount < lbl_8034C2FC)
                    field_script_state.mode = 4;
            }
            break;
        case 3:
            script_rumble_advance();
            break;
        case 4:
            rumble_stop_and_clear(field_script_state.handle);
            field_script_state.mode = 0;
            break;
        }
    }
    {
        u32 a = field_script_state.packed0;
        u8 *bytes = script_byte_variables.bytes;
        bytes[0] = a;
        bytes[1] = a >> 8;
        bytes[2] = a >> 16;
        bytes[3] = a >> 24;
        bytes[4] = field_script_state.packed1;
        bytes[5] = field_script_state.packed1 >> 8;
        bytes[6] = field_script_state.packed1 >> 16;
        bytes[7] = field_script_state.packed1 >> 24;
    }
    script_light_tracks_step();
    {
        s32 scene = camera_kind_current();
        input.value = live_camera.value;
        input.type = 2;
        input.id = IsDefaultScene(scene) ? 2 : 5;
    }
    input.field28 = field_script_state.sceneValue;
    camera_submit_request(&field_script_state.position, field_script_state.context, &input);
}
