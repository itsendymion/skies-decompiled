typedef unsigned char u8;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80210CE4Record {
    s32 active;
    u8 pad_04[0x14];
    u32 callbackIndex;
    u8 pad_1C[0x18];
} Fn80210CE4Record;

typedef struct Fn80210CE4Global {
    u8 pad_00[0x10];
    Fn80210CE4Record *records;
} Fn80210CE4Global;

typedef struct Fn80210CE4CallbackEntry {
    u32 flags;
    u16 kind;
    u8 pad_06[6];
} Fn80210CE4CallbackEntry;

extern Fn80210CE4Global field_script_state;
extern Fn80210CE4CallbackEntry script_opcode_table[];
extern void script_task_destruct(u32 index);

void script_tasks_destroy_bulk(void *unused)
{
    u32 byteOffset;
    s32 index;

    byteOffset = 0;
    index = 0;
    do {
        Fn80210CE4Record *record =
            (Fn80210CE4Record *)((u8 *)field_script_state.records + byteOffset);

        if (record->active == 1 &&
            script_opcode_table[record->callbackIndex].kind == 0xFFFE) {
            script_task_destruct(index);
        }
        index++;
        byteOffset += sizeof(Fn80210CE4Record);
    } while (index < 0x180);
}
