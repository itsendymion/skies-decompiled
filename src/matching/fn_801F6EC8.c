typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ScriptSlotFindByIdEntry {
    s32 active;
    s32 identifier;
} ScriptSlotFindByIdEntry;

typedef struct ScriptSlotFindByIdGlobal {
    u8 pad_00[0x18];
    ScriptSlotFindByIdEntry entries[0x100];
} ScriptSlotFindByIdGlobal;

extern ScriptSlotFindByIdGlobal field_script_state;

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
