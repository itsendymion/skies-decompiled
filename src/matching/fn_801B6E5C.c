typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct ShopDrawEquipmentDetailTextPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    char pad_0c[0x4a];
    u16 field_56;
} ShopDrawEquipmentDetailTextPayload28;

typedef struct ShopDrawEquipmentDetailTextTask {
    char pad_00[0x28];
    ShopDrawEquipmentDetailTextPayload28 *payload28;
} ShopDrawEquipmentDetailTextTask;

typedef struct ShopDrawEquipmentDetailTextTables {
    char pad_00[0x1c];
    void *strings[8];
    void *resources[8];
    void *attachments[8];
} ShopDrawEquipmentDetailTextTables;

extern s8 script_byte_variables[];
extern u32 shop_detail_item;
extern ShopDrawEquipmentDetailTextTables selection_panel_record;
extern char wanted_unnamed_text[];
extern char equipment_detail_label2[7];
extern char equipment_detail_label1[5];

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

static inline const char *table_string(ShopDrawEquipmentDetailTextTables *table, u16 index)
{
    u32 offset = index * sizeof(void *);
    void **list = table->strings;

    return *(const char **)((char *)list + offset);
}

static inline void *table_resource(ShopDrawEquipmentDetailTextTables *table, u16 index)
{
    void **list = table->resources;

    return list[index];
}

static inline void *table_attachment(ShopDrawEquipmentDetailTextTables *table, u16 index)
{
    void **list = table->attachments;

    return list[index];
}

void shop_draw_equipment_detail_text(ShopDrawEquipmentDetailTextTask *task) {
    char data[0x20];
    ShopDrawEquipmentDetailTextTables *table;

    table = &selection_panel_record;
    task->payload28->field_56 = shop_detail_item;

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
            equipment_detail_label2);

        text_queue_number(
            (s32)(lbl_8034BA2C + (lbl_8034B894 + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            table_attachment(table, (u16)task->payload28->field_56),
            0xC005);

        text_queue_at_position(
            (s32)(lbl_8034BA30 + (lbl_8034B974 + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            equipment_detail_label1);
        break;
    case 3:
        if (task->payload28->field_56 != 5) {
            fn_8025F120(
                data,
                table_string(table, (u16)task->payload28->field_56));
        } else {
            fn_8025F120(data, wanted_unnamed_text);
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
            equipment_detail_label2);

        text_queue_number(
            (s32)(lbl_8034BA2C + (lbl_8034B894 + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            table_attachment(table, (u16)task->payload28->field_56),
            0xC005);

        text_queue_at_position(
            (s32)(lbl_8034BA30 + (lbl_8034B974 + task->payload28->field_04)),
            (s32)(lbl_8034B8D8 + task->payload28->field_08),
            equipment_detail_label1);
        break;
    }
}
