typedef float f32;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ScriptEntryTestNumberEntry {
    u32 packedOffset;
    char name[0x10];
} ScriptEntryTestNumberEntry;

typedef struct ScriptEntryTestNumberGlobal {
    u8 *base;
    void *selected;
    u8 pad_0008[0x818];
    ScriptEntryTestNumberEntry *entries;
    u32 entryCount;
} ScriptEntryTestNumberGlobal;

extern ScriptEntryTestNumberGlobal field_script_state;
__declspec(section ".sdata2") extern const char script_entry_select_number_format[];
extern const f32 lbl_8034C2C8;
extern s32 fn_8025CB24(char *destination, const char *format, ...);
extern s32 strlen(const char *text);
extern s32 fn_8025EF88(const char *left, const char *right);
extern f32 script_eval_expression(u8 **cursor);

static inline void *FindEntry(const char *name)
{
    s32 nameLength;
    u32 byteOffset;
    u32 index;

    if (name == 0) {
        return 0;
    }

    nameLength = strlen(name);
    index = 0;
    byteOffset = index;
    while (index < field_script_state.entryCount) {
        if (fn_8025EF88(name,
                        (char *)field_script_state.entries + byteOffset + 4) == 0) {
            s32 entryLength =
                strlen((char *)field_script_state.entries + byteOffset + 4);

            if (entryLength == nameLength) {
                return field_script_state.base +
                       (field_script_state.entries[index].packedOffset &
                        0xFFFFFFFC);
            }
        }
        byteOffset += sizeof(ScriptEntryTestNumberEntry);
        index++;
    }

    return 0;
}

s32 script_entry_test_number(u32 value)
{
    u8 *cursor;
    char name[0x14];
    f32 decoded;
    s32 result;

    fn_8025CB24(name, script_entry_select_number_format, value);
    cursor = FindEntry(name);
    if (cursor == 0) {
        return 0;
    }

    cursor += 4;
    result = 0;
    decoded = script_eval_expression(&cursor);
    if (decoded != lbl_8034C2C8) {
        result = 1;
    }
    return result;
}
