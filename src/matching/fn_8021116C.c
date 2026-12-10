typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn8021116CRecord {
    s32 active;
    u8 pad_04[0x14];
    u32 callbackIndex;
    u8 pad_1C[0x18];
} Fn8021116CRecord;

typedef struct Fn8021116CGlobal {
    u8 pad_00[0x10];
    Fn8021116CRecord *records;
} Fn8021116CGlobal;

extern Fn8021116CGlobal field_script_state;

int script_task_uses_callback(u32 callbackIndex)
{
    u32 index;

    for (index = 0; index < 0x180; index++) {
        if (field_script_state.records[index].active != 0 &&
            field_script_state.records[index].callbackIndex == callbackIndex) {
            return 1;
        }
    }
    return 0;
}
