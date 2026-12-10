typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u32 cursor;
} ParserState;

typedef struct Entry {
    s8 first;
    s8 second;
    u16 duration;
} Entry;

extern u8 field_script_state[];
extern f32 lbl_8034C1E0;
extern f32 script_eval_expression(u8 **cursor);
extern u32 rumble_default_channel(void);

s32 script_cmd_load_pair_table(u32 flags, ParserState *state) {
    if ((flags & 1) != 0) {
        u32 *cursor;
        Entry *entries;
        s32 index;
        s32 count;
        Entry *entry;
        f32 sentinel;
        s32 first;
        u8 *globals;

        cursor = (u32 *)(state->cursor + 4);
        count = *cursor++;
        *(u32 *)(field_script_state + 0x828) = rumble_default_channel();
        sentinel = lbl_8034C1E0;
        entries = (Entry *)(field_script_state + 0x848);
        entry = entries;
        index = 0;
        *(u16 *)(field_script_state + 0x842) = 0;
        *(u32 *)(field_script_state + 0x844) = 0;
        *(u32 *)(field_script_state + 0x83C) = 0;

        while (index < count) {
            s32 value;

            if (sentinel == *(f32 *)cursor) {
                cursor += 1;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression((u8 **)&cursor);
            }
            entry->first = value;

            if (sentinel == *(f32 *)cursor) {
                cursor += 1;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression((u8 **)&cursor);
            }
            entry->second = value;

            if (sentinel == *(f32 *)cursor) {
                cursor += 1;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression((u8 **)&cursor);
            }
            entry->duration = value;

            if (entry->duration == 0) {
                *(s32 *)(field_script_state + 0x838) = entry->second;
                *(u16 *)(field_script_state + 0x840) = index + 1;
                break;
            }
            entry += 1;
            index += 1;
        }

        if (index >= count) {
            entry[-1].duration = 0;
            *(u16 *)(field_script_state + 0x840) = count;
            *(s32 *)(field_script_state + 0x838) = entry[-1].second;
        }

        first = entries[0].first;
        globals = field_script_state;
        *(f32 *)(globals + 0x830) = first;
        *(u32 *)(globals + 0x82C) = 3;
        state->cursor = (u32)cursor;
    }
    return 0;
}
