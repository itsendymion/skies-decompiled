typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80210450Entry {
    u32 packedOffset;
    char name[0x10];
} Fn80210450Entry;

typedef struct Fn80210450Global {
    u8 *base;
    void *selected;
    u8 pad_0008[0x818];
    Fn80210450Entry *entries;
    u32 entryCount;
    u8 pad_0828[0x104C];
    s32 initialized;
} Fn80210450Global;

extern Fn80210450Global field_script_state;
extern s32 strlen(const char *text);
extern s32 fn_8025EF88(const char *left, const char *right);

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
        byteOffset += sizeof(Fn80210450Entry);
        index++;
    }

    return 0;
}

void *script_entry_select_name(const char *name)
{
    void *result;

    if (field_script_state.initialized == 1) {
        return 0;
    }

    field_script_state.initialized = 1;
    result = FindEntry(name);
    if (result == 0) {
        return 0;
    }

    field_script_state.selected = result;
    return result;
}
