typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn801F6FC8Entry {
    s32 active;
    s32 identifier;
} Fn801F6FC8Entry;

typedef struct Fn801F6FC8Global {
    u8 pad_00[0x18];
    Fn801F6FC8Entry slots[0x100];
} Fn801F6FC8Global;

extern Fn801F6FC8Global field_script_state;

s16 script_slot_reserve(s32 identifier)
{
    s32 index;

    for (index = 0; index < 0x100; index++) {
        if (field_script_state.slots[index].active != 0 &&
            field_script_state.slots[index].identifier == identifier) {
            return -1;
        }
    }

    for (index = 0; index < 0x100; index++) {
        if (field_script_state.slots[index].active == 0) {
            field_script_state.slots[index].active = 1;
            field_script_state.slots[index].identifier = identifier;
            return (s16)index;
        }
    }

    return -1;
}
