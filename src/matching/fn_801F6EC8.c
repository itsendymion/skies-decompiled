typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn801F6EC8Entry {
    s32 active;
    s32 identifier;
} Fn801F6EC8Entry;

typedef struct Fn801F6EC8Global {
    u8 pad_00[0x18];
    Fn801F6EC8Entry entries[0x100];
} Fn801F6EC8Global;

extern Fn801F6EC8Global field_script_state;

s16 script_slot_find_by_id(s32 identifier)
{
    s32 index;

    for (index = 0; index < 0x100; index++) {
        if (field_script_state.entries[index].identifier == identifier) {
            return (s16)index;
        }
    }

    return -1;
}
