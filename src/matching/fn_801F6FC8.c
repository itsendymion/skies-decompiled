typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct ScriptSlotReserveEntry {
    s32 active;
    s32 identifier;
} ScriptSlotReserveEntry;

typedef struct ScriptSlotReserveGlobal {
    u8 pad_00[0x18];
    ScriptSlotReserveEntry slots[0x100];
} ScriptSlotReserveGlobal;

extern ScriptSlotReserveGlobal field_script_state;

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
