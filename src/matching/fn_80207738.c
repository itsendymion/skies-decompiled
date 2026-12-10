typedef unsigned int u32;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn80207738Input {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 field_10;
} Fn80207738Input;

typedef struct Fn80207738Record {
    s32 active;
    u32 field_04;
    u32 field_08;
    void *object;
    u16 field_10;
    u16 field_12;
    u32 field_14;
    u32 field_18;
    Fn80207738Input *cursor_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
} Fn80207738Record;

typedef struct Fn80207738Global {
    u32 fields_00[6];
    struct {
        s32 active;
        u32 field_04;
    } entries[0x100];
} Fn80207738Global;

extern Fn80207738Global field_script_state;
extern Fn80207738Input lbl_802D4D68;
extern s16 script_cmd_create_objects_tag0f(u32 flags, Fn80207738Record *record);
extern int script_task_record_insert(Fn80207738Record *record);

void resource_slots_post_create(u32 arg0, u32 arg1)
{
    Fn80207738Record record;
    Fn80207738Input input;
    s32 index;

    for (index = 0; index < 0x100; index++) {
        if (field_script_state.entries[index].active != 0) {
            input = lbl_802D4D68;
            record.cursor_1C = &input;
            input.field_00 = arg0;
            input.field_04 = arg1 + 0x08000000;
            input.field_0C = index + 0x08000000;

            record.field_30 = 0;
            record.field_18 = arg0;
            if (script_cmd_create_objects_tag0f(1, &record) == 1) {
                record.active = 1;
                record.field_10 = 0;
                record.field_08 = 0;
                script_task_record_insert(&record);
            }
        }
    }
}
