typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipBattleListDrawRowsObject {
    u8 pad00[0x14];
    f32 field14;
    f32 field18;
} ShipBattleListDrawRowsObject;

typedef struct ShipBattleListDrawRowsPayload {
    u8 pad00[0x0C];
    const char *entries[6];
    s8 textIds[6];
    s8 resourceIds[6];
    u8 pad30[4];
} ShipBattleListDrawRowsPayload;

typedef struct ShipBattleListDrawRowsState {
    u8 pad00[0x24];
    ShipBattleListDrawRowsPayload *payload;
    ShipBattleListDrawRowsObject **resources;
} ShipBattleListDrawRowsState;

typedef struct ShipBattleListDrawRowsDrawArg {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} ShipBattleListDrawRowsDrawArg;

extern ShipBattleListDrawRowsState *ship_battle_list;
extern void *ship_hud_sprites2;
extern const f32 lbl_8034A4D8;
extern const f32 lbl_8034A4F0;
extern const f32 lbl_8034A4F4;
extern const f32 lbl_8034A4F8;
extern const char ship_battle_list_draw_rows_text[4];
extern const char ship_battle_list_draw_rows_number_format[4];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 amount);
extern void *sprite_file_find_group(void *table, s32 index);
extern void ship_draw_sprite_group_context_f0(ShipBattleListDrawRowsDrawArg *arg);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_add_debug_line(s16 x, s16 y, const char *format, ...);

void ship_battle_list_draw_rows(void) {
    f32 saved;
    const char *entry;
    s16 row;
    s8 textId;
    s8 index;
    s32 y;
    saved = text_style_get_depth();

    text_style_set_depth(lbl_8034A4F0);
    for (index = 0; index < 6; index++) {
        ShipBattleListDrawRowsPayload *payload;
        s8 resourceId;
        ShipBattleListDrawRowsDrawArg arg;

        text_colour_stack_push();
        payload = ship_battle_list->payload;
        entry = payload->entries[index];
        if (entry != 0) {
            row = index * 0x18;
            resourceId = payload->resourceIds[index];
            textId = payload->textIds[index];

            switch (resourceId) {
            case 0:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x40);
                break;
            case 1:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x41);
                break;
            case 2:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x42);
                break;
            case 3:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x43);
                break;
            case 4:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x44);
                break;
            case 5:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x45);
                break;
            case 6:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x46);
                break;
            case 7:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x47);
                break;
            case 8:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x54);
                break;
            case 9:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x55);
                break;
            case 10:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x61);
                break;
            case 11:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x71);
                break;
            case 12:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x62);
                break;
            case 13:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x88);
                break;
            default:
                ship_battle_list->resources[0x0B] = sprite_file_find_group(ship_hud_sprites2, 0x47);
                break;
            }

            y = row + 0x12D;
            arg.list = ship_battle_list->resources[0x0B];
            ((ShipBattleListDrawRowsObject *)arg.list)->field14 = lbl_8034A4F4;
            ((ShipBattleListDrawRowsObject *)arg.list)->field18 = (f32)y;
            arg.field04 = lbl_8034A4F0;
            arg.field08 = lbl_8034A4D8;
            arg.flags = 0;
            arg.mode = 0;
            {
                u32 active;
                active = ((s8 *)ship_battle_list->payload)[0x30] & (1 << index);
                active = active != 0;
                if ((s32)active == 1) {
                    arg.field14 = lbl_8034A4D8;
                    text_style_set_colour((s32)0xFFC8C8C8);
                } else {
                    arg.field14 = lbl_8034A4F8;
                    text_style_set_colour((s32)0xFF606060);
                }
            }
            arg.field18 = lbl_8034A4D8;
            ship_draw_sprite_group_context_f0(&arg);
            text_queue_at_position(0x144, y, entry);
            if (textId != -1) {
                if (textId == -2) {
                    text_queue_at_position(0x21C, y, ship_battle_list_draw_rows_text);
                } else {
                    text_add_debug_line(0x21C, y, ship_battle_list_draw_rows_number_format, textId);
                }
            }
        }
        text_colour_stack_pop(1);
    }
    text_style_set_depth(saved);
}
