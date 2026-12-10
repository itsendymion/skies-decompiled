typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct Fn801B6E5CPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    char pad_0c[0x4a];
    u16 field_56;
} Fn801B6E5CPayload28;

typedef struct Fn801B6E5CTask {
    char pad_00[0x28];
    Fn801B6E5CPayload28 *payload28;
} Fn801B6E5CTask;

typedef struct Fn801B6E5CTables {
    char pad_00[0x1c];
    void *strings[8];
    void *resources[8];
    void *attachments[8];
} Fn801B6E5CTables;

extern s8 script_byte_variables[];
extern u32 lbl_80347198;
extern Fn801B6E5CTables lbl_802EBF60;
extern char lbl_802B8F70[];
extern char lbl_8034BA24[7];
extern char lbl_8034B86C[5];

extern const f32 lbl_8034B8C8;
extern const f32 lbl_8034B8D8;
extern const f32 lbl_8034B894;
extern const f32 lbl_8034B974;
extern const f32 lbl_8034B8DC;
extern const f32 lbl_8034BA20;
extern const f32 lbl_8034BA2C;
extern const f32 lbl_8034BA30;

extern char *fn_8025F120(char *dst, const char *src);
extern void text_queue_at_position(s32 x, s32 y, void *data);
extern void text_queue_number(s32 x, s32 y, void *data, s32 arg3);

static inline const char *table_string(Fn801B6E5CTables *table, u16 index)
{
    u32 offset = index * sizeof(void *);
    void **list = table->strings;

    return *(const char **)((char *)list + offset);
}

static inline void *table_resource(Fn801B6E5CTables *table, u16 index)
{
    void **list = table->resources;

    return list[index];
}

static inline void *table_attachment(Fn801B6E5CTables *table, u16 index)
{
    void **list = table->attachments;

    return list[index];
}

void shop_draw_equipment_detail_text(Fn801B6E5CTask *task) {
    char data[0x20];
    Fn801B6E5CTables *table;

    table = &lbl_802EBF60;
    task->payload28->field_56 = lbl_80347198;

    switch (script_byte_variables[task->payload28->field_56 + 0x64]) {
    case 0:
        break;
    case 1:
    case 2:
        fn_8025F120(
            data,
            table_string(table, (u16)task->payload28->field_56));

        text_queue_at_position(
            (s32)(lbl_8034B8DC + task->payload28->field_04),
            (s32)(lbl_8034B8C8 + task->payload28->field_08),
            table_resource(table, (u16)task->payload28->field_56));

        text_queue_at_position(
            (s32)(lbl_8034B8DC + task->payload28->field_04),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            data);

        text_queue_at_position(
            (s32)(lbl_8034BA20 + (lbl_8034B8DC + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            lbl_8034BA24);

        text_queue_number(
            (s32)(lbl_8034BA2C + (lbl_8034B894 + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            table_attachment(table, (u16)task->payload28->field_56),
            0xC005);

        text_queue_at_position(
            (s32)(lbl_8034BA30 + (lbl_8034B974 + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            lbl_8034B86C);
        break;
    case 3:
        if (task->payload28->field_56 != 5) {
            fn_8025F120(
                data,
                table_string(table, (u16)task->payload28->field_56));
        } else {
            fn_8025F120(data, lbl_802B8F70);
        }

        text_queue_at_position(
            (s32)(lbl_8034B8DC + task->payload28->field_04),
            (s32)(lbl_8034B8C8 + task->payload28->field_08),
            table_resource(table, (u16)task->payload28->field_56));

        text_queue_at_position(
            (s32)(lbl_8034B8DC + task->payload28->field_04),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            data);

        text_queue_at_position(
            (s32)(lbl_8034BA20 + (lbl_8034B8DC + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            lbl_8034BA24);

        text_queue_number(
            (s32)(lbl_8034BA2C + (lbl_8034B894 + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            table_attachment(table, (u16)task->payload28->field_56),
            0xC005);

        text_queue_at_position(
            (s32)(lbl_8034BA30 + (lbl_8034B974 + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            lbl_8034B86C);
        break;
    }
}
