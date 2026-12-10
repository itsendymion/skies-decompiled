typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80210F74Object {
    u32 field_00;
    u32 recordIndex;
} Fn80210F74Object;

typedef struct Fn80210F74Record {
    s32 active;
    u32 field_04;
    u32 field_08;
    Fn80210F74Object *object;
    u32 field_10;
    u32 recordIndex;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
} Fn80210F74Record;

typedef struct Fn80210F74Global {
    u8 pad_00[0x0A];
    s16 activeCount;
    u8 pad_0C[4];
    Fn80210F74Record *records;
} Fn80210F74Global;

extern Fn80210F74Global field_script_state;

int script_task_record_insert(Fn80210F74Record *source)
{
    s32 index;

    for (index = 0; index < 0x180; index++) {
        if (field_script_state.records[index].active == 0) {
            field_script_state.records[index] = *source;
            field_script_state.records[index].recordIndex = index;
            field_script_state.activeCount++;
            if (source->object != 0) {
                source->object->recordIndex = index;
            }
            return 1;
        }
    }
    return 0;
}
