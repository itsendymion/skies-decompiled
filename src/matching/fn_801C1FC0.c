typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShopPreviewMemberEquipmentItemState {
    s16 id;
    s16 category;
    s16 value_4;
    s16 values[7];
    u8 pad_14[4];
} ShopPreviewMemberEquipmentItemState;

typedef struct ShopPreviewMemberEquipmentEntityRow {
    s8 id;
    u8 pad_01[5];
    s16 selected[3];
    u8 pad_0C[4];
    s16 stats[7];
    u8 pad_1E[6];
} ShopPreviewMemberEquipmentEntityRow;

typedef struct ShopPreviewMemberEquipmentEntityTable {
    u8 pad_00[0x3C];
    ShopPreviewMemberEquipmentEntityRow rows[4];
} ShopPreviewMemberEquipmentEntityTable;

typedef struct ShopPreviewMemberEquipmentOutput {
    u8 index;
    u8 pad_01[3];
    ShopPreviewMemberEquipmentItemState primary;
    ShopPreviewMemberEquipmentItemState secondary;
    s16 selected_id;
    u8 pad_36[2];
    s16 special;
    s16 current[7];
    u8 pad_48[4];
    u32 forward_colors[7];
    s16 object_id;
    u8 pad_6A[2];
    s16 sentinel;
    s16 baseline[7];
    u8 pad_7C[4];
    u32 reverse_colors[7];
} ShopPreviewMemberEquipmentOutput;

typedef struct ShopPreviewMemberEquipmentRoot {
    u8 pad_00[0x24];
    ShopPreviewMemberEquipmentEntityTable *entities;
    ShopPreviewMemberEquipmentOutput *outputs;
} ShopPreviewMemberEquipmentRoot;

extern ShopPreviewMemberEquipmentRoot *shop_screen_task;
extern u8 game_progress[];
extern const char shop_preview_member_equipment_message[];

extern void debug_print_compiled_out(const char *format, ...);
extern s32 item_category(s32 id);
extern s32 equipment_check_usable(s32 entity, s32 id);
extern void party_member_set_weapon(s32 entity, s32 id);
extern void party_member_set_armor(s32 entity, s32 id);
extern void party_member_set_accessory(s32 entity, s32 id);
extern void shop_copy_party_member(u8 index);
extern s32 shop_fill_equipment_stats(ShopPreviewMemberEquipmentItemState *state, s32 id);

#define ENTITY_ROW(index_value)                                               \
    (shop_screen_task->entities->rows[(index_value)])

#define COPY_ENTITY_STATS(destination)                                        \
    do {                                                                      \
        (destination)[0] = ENTITY_ROW(index).stats[0];                        \
        (destination)[1] = ENTITY_ROW(index).stats[1];                        \
        (destination)[2] = ENTITY_ROW(index).stats[2];                        \
        (destination)[3] = ENTITY_ROW(index).stats[3];                        \
        (destination)[4] = ENTITY_ROW(index).stats[4];                        \
        (destination)[5] = ENTITY_ROW(index).stats[5];                        \
        (destination)[6] = ENTITY_ROW(index).stats[6];                        \
    } while (0)

#define HANDLE_CATEGORY(selected_index, setter)                               \
    do {                                                                      \
        shop_fill_equipment_stats(&output->secondary, -1);                                  \
        selected = ENTITY_ROW(index).selected[(selected_index)];              \
        shop_fill_equipment_stats(&output->primary, selected);                              \
        output->selected_id = selected;                                       \
        COPY_ENTITY_STATS(output->current);                                   \
        if ((selected_index) == 0) {                                          \
            output->special = *(s8 *)(                                       \
                game_progress +                                               \
                ((u16)(s8)ENTITY_ROW((u8)raw_index).id * 0x5C) + 0x0F);      \
        } else {                                                              \
            output->special = -1;                                             \
        }                                                                     \
        if (equipment_check_usable(ENTITY_ROW(index).id, object_id) != 0 ||              \
            (s16)object_id == -1) {                                           \
            setter(ENTITY_ROW(index).id, object_id);                          \
            shop_copy_party_member((u8)raw_index);                                       \
            output->object_id = object_id;                                    \
            COPY_ENTITY_STATS(output->baseline);                              \
            output->sentinel = -1;                                            \
            setter(ENTITY_ROW(index).id, selected);                           \
            shop_copy_party_member((u8)raw_index);                                       \
            if (equipment_check_usable(ENTITY_ROW(index).id, object_id) != 0) {          \
                shop_fill_equipment_stats(&output->secondary, object_id);                   \
            }                                                                 \
        }                                                                     \
    } while (0)

#define WRITE_COLOR(destination, left_value, right_value)                     \
    do {                                                                      \
        u32 color;                                                            \
        s16 color_left;                                                       \
        s16 color_right;                                                      \
        color_right = (right_value);                                          \
        color_left = (left_value);                                            \
        if (equipment_check_usable(ENTITY_ROW(index).id, object_id) == 0) {              \
            color = 0x40201008;                                               \
        } else if (color_left == color_right) {                               \
            color = 0xFF201008;                                               \
        } else if (color_left < color_right) {                                \
            color = 0xFF00A000;                                               \
        } else {                                                              \
            color = 0xFFA00000;                                               \
        }                                                                     \
        (destination) = color;                                                \
    } while (0)

void shop_preview_member_equipment(s32 object_id, s32 raw_index)
{
    s32 selected;
    ShopPreviewMemberEquipmentOutput *output;
    u16 index;
    s32 category;

    if ((u16)raw_index >= 4) {
        debug_print_compiled_out(shop_preview_member_equipment_message, (u16)raw_index);
    }

    index = (u16)raw_index;
    output = &shop_screen_task->outputs[index];
    output->index = (u8)raw_index;

    if ((s16)object_id == -1) {
        category = -1;
    } else {
        category = item_category(object_id);
    }

    switch (category) {
    case 0:
        HANDLE_CATEGORY(0, party_member_set_weapon);
        break;
    case 1:
        HANDLE_CATEGORY(1, party_member_set_armor);
        break;
    case 2:
        HANDLE_CATEGORY(2, party_member_set_accessory);
        break;
    case 5:
    case 6:
        break;
    case 3:
    case 4:
    default:
        shop_fill_equipment_stats(&output->secondary, -1);
        shop_fill_equipment_stats(&output->primary, -1);
        break;
    }

    WRITE_COLOR(output->forward_colors[0], output->current[0],
                output->baseline[0]);
    WRITE_COLOR(output->forward_colors[1], output->current[1],
                output->baseline[1]);
    WRITE_COLOR(output->forward_colors[2], output->current[2],
                output->baseline[2]);
    WRITE_COLOR(output->forward_colors[3], output->current[3],
                output->baseline[3]);
    WRITE_COLOR(output->forward_colors[4], output->current[4],
                output->baseline[4]);
    WRITE_COLOR(output->forward_colors[5], output->current[5],
                output->baseline[5]);
    WRITE_COLOR(output->forward_colors[6], output->current[6],
                output->baseline[6]);

    WRITE_COLOR(output->reverse_colors[0], output->baseline[0],
                output->current[0]);
    WRITE_COLOR(output->reverse_colors[1], output->baseline[1],
                output->current[1]);
    WRITE_COLOR(output->reverse_colors[2], output->baseline[2],
                output->current[2]);
    WRITE_COLOR(output->reverse_colors[3], output->baseline[3],
                output->current[3]);
    WRITE_COLOR(output->reverse_colors[4], output->baseline[4],
                output->current[4]);
    WRITE_COLOR(output->reverse_colors[5], output->baseline[5],
                output->current[5]);
    WRITE_COLOR(output->reverse_colors[6], output->baseline[6],
                output->current[6]);
}
