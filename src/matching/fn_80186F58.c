typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Sprite {
    u8 pad_00[0x14];
    s32 frame_14;
} Sprite;

typedef struct Resource {
    u8 pad_00[4];
    Sprite *sprite_04;
    u8 pad_08[0x0C];
    f32 x_14;
    f32 y_18;
} Resource;

/* Party member record in the save block; id_10 is compared with an entry's owner. */
typedef struct Member {
    u8 pad_00[0x10];
    s16 id_10;
    u8 pad_12[0x4A];
} Member;

typedef struct Entry {
    s8 kind_00;
    u8 pad_01[3];
    s32 owner_04;
    char *name_08;
    u32 members_0C;
    char *text_10[7];
} Entry;

typedef struct DisplayState {
    s8 subtype_00;
    s8 mode_01;
    u8 pad_02[6];
    Entry *entry_08;
} DisplayState;

typedef struct Payload {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 depth_74;
    f32 scale_78;
    void *arg_7C;
    void *arg_80;
    u8 pad_84[0x38];
    DisplayState *state_BC;
} Payload;

typedef enum ItemPanelDrawBool {
    FALSE_80186F58,
    TRUE_80186F58
} ItemPanelDrawBool;

extern void *field_menu_sprites2;
extern void *field_menu_sprites3;
extern Member game_progress[];
extern char menu_empty_name[];

extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
extern Resource *sprite_file_find_group(void *table, s32 index);
extern void field_menu_tint_icon_by_member(s8 member, Resource *resource);
extern void field_menu_fill_stat_row(s8 slot, s32 value, s8 state);
extern void text_queue_at_position(s16 x, s16 y, char *text);
extern void sprite_group_draw_quads_state2_default(Resource *resource, f32 depth, f32 scale,
                        f32 scale_x, f32 scale_y, void *arg0, void *arg1,
                        s32 flag);
extern void sprite_group_emit_menu_fourth(Resource *resource, f32 depth, f32 scale,
                        f32 scale_x, f32 scale_y, void *arg0, void *arg1);
extern void menu_draw_eight_digit_number(char *text, f32 x, f32 y, f32 depth, u32 color,
                        s32 flag);

void item_panel_draw(Payload *payload)
{
    DisplayState *state = payload->state_BC;
    Resource *icon;
    Resource *frame;
    s16 member;
    ItemPanelDrawBool found;
    Member *record;
    s16 x = payload->x_2C;
    s16 y = payload->y_30;
    f32 saved = text_style_get_depth();

    text_style_set_depth(10.0f + payload->depth_74);
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);

    switch (state->mode_01) {
    case 0:
        for (member = 0; member < 6; member++) {
            found = (state->entry_08->members_0C & (1 << member)) != 0;
            if ((s32)found == TRUE_80186F58) {
                break;
            }
        }
        switch (member) {
        case 0: icon = sprite_file_find_group(field_menu_sprites2, 0x2B); break;
        case 1: icon = sprite_file_find_group(field_menu_sprites2, 0x2C); break;
        case 2: icon = sprite_file_find_group(field_menu_sprites2, 0x2D); break;
        case 3: icon = sprite_file_find_group(field_menu_sprites2, 0x2E); break;
        case 4: icon = sprite_file_find_group(field_menu_sprites2, 0x2F); break;
        case 5: icon = sprite_file_find_group(field_menu_sprites2, 0x30); break;
        default: icon = sprite_file_find_group(field_menu_sprites2, 0x2B); break;
        }
        field_menu_tint_icon_by_member(member, icon);
        break;
    case 1:
        icon = sprite_file_find_group(field_menu_sprites2, 0x31);
        break;
    case 2:
        icon = sprite_file_find_group(field_menu_sprites2, 0x33);
        break;
    case 3:
        switch (state->entry_08->kind_00) {
        case 1:
            for (member = 0; member < 6; member++) {
                found = (state->entry_08->members_0C & (1 << member)) != 0;
                if ((s32)found == TRUE_80186F58) {
                    break;
                }
            }
            switch (member) {
            case 0: icon = sprite_file_find_group(field_menu_sprites2, 0x2B); break;
            case 1: icon = sprite_file_find_group(field_menu_sprites2, 0x2C); break;
            case 2: icon = sprite_file_find_group(field_menu_sprites2, 0x2D); break;
            case 3: icon = sprite_file_find_group(field_menu_sprites2, 0x2E); break;
            case 4: icon = sprite_file_find_group(field_menu_sprites2, 0x2F); break;
            case 5: icon = sprite_file_find_group(field_menu_sprites2, 0x30); break;
            default: icon = sprite_file_find_group(field_menu_sprites2, 0x2B); break;
            }
            record = &game_progress[member];
            if (record->id_10 == state->entry_08->owner_04) {
                field_menu_tint_icon_by_member(member, icon);
            } else {
                icon->sprite_04->frame_14 = -1;
            }
            break;
        case 2:
            icon = sprite_file_find_group(field_menu_sprites2, 0x31);
            break;
        case 3:
            icon = sprite_file_find_group(field_menu_sprites2, 0x33);
            break;
        }
        break;
    case 5:
        field_menu_fill_stat_row(5, game_progress[2].id_10, 1);
        icon = sprite_file_find_group(field_menu_sprites2, 0x2D);
        if (game_progress[2].id_10 == state->entry_08->owner_04) {
            field_menu_tint_icon_by_member(2, icon);
        } else {
            icon->sprite_04->frame_14 = -1;
        }
        break;
    }

    icon->x_14 = x + 0x18;
    icon->y_18 = y + 6;
    sprite_group_draw_quads_state2_default(icon, 10.0f + payload->depth_74, payload->scale_78, 1.0f, 1.0f,
                payload->arg_80, payload->arg_7C, 1);
    icon->sprite_04->frame_14 = -1;

    if (state->entry_08->owner_04 == -1) {
        text_queue_at_position(x + 0x32, y + 6, menu_empty_name);
    } else {
        text_queue_at_position(x + 0x32, y + 6, state->entry_08->name_08);
    }

    frame = sprite_file_find_group(field_menu_sprites3, 0x10);
    frame->x_14 = x + 4;
    frame->y_18 = y + 0x1E;
    sprite_group_emit_menu_fourth(frame, 10.0f + payload->depth_74, payload->scale_78, 1.0f, 1.0f,
                payload->arg_80, payload->arg_7C);
    menu_draw_eight_digit_number(state->entry_08->text_10[0], x + 0x33, y + 0x22,
                10.0f + payload->depth_74, 0xFF201008, 0);

    frame = sprite_file_find_group(field_menu_sprites3, 0x11);
    frame->x_14 = x + 0x4C;
    frame->y_18 = y + 0x1E;
    sprite_group_emit_menu_fourth(frame, 10.0f + payload->depth_74, payload->scale_78, 1.0f, 1.0f,
                payload->arg_80, payload->arg_7C);
    menu_draw_eight_digit_number(state->entry_08->text_10[1], x + 0x7B, y + 0x22,
                10.0f + payload->depth_74, 0xFF201008, 0);

    frame = sprite_file_find_group(field_menu_sprites3, 0x12);
    frame->x_14 = x + 0x94;
    frame->y_18 = y + 0x1E;
    sprite_group_emit_menu_fourth(frame, 10.0f + payload->depth_74, payload->scale_78, 1.0f, 1.0f,
                payload->arg_80, payload->arg_7C);
    menu_draw_eight_digit_number(state->entry_08->text_10[2], x + 0xC3, y + 0x22,
                10.0f + payload->depth_74, 0xFF201008, 0);

    frame = sprite_file_find_group(field_menu_sprites3, 0x13);
    frame->x_14 = x + 0xDC;
    frame->y_18 = y + 0x1E;
    sprite_group_emit_menu_fourth(frame, 10.0f + payload->depth_74, payload->scale_78, 1.0f, 1.0f,
                payload->arg_80, payload->arg_7C);
    menu_draw_eight_digit_number(state->entry_08->text_10[3], x + 0x10B, y + 0x22,
                10.0f + payload->depth_74, 0xFF201008, 0);

    frame = sprite_file_find_group(field_menu_sprites3, 0x14);
    frame->x_14 = x + 4;
    frame->y_18 = y + 0x36;
    sprite_group_emit_menu_fourth(frame, 10.0f + payload->depth_74, payload->scale_78, 1.0f, 1.0f,
                payload->arg_80, payload->arg_7C);
    menu_draw_eight_digit_number(state->entry_08->text_10[4], x + 0x33, y + 0x3A,
                10.0f + payload->depth_74, 0xFF201008, 0);

    frame = sprite_file_find_group(field_menu_sprites3, 0x15);
    frame->x_14 = x + 0x4C;
    frame->y_18 = y + 0x36;
    sprite_group_emit_menu_fourth(frame, 10.0f + payload->depth_74, payload->scale_78, 1.0f, 1.0f,
                payload->arg_80, payload->arg_7C);
    menu_draw_eight_digit_number(state->entry_08->text_10[5], x + 0x7B, y + 0x3A,
                10.0f + payload->depth_74, 0xFF201008, 0);

    frame = sprite_file_find_group(field_menu_sprites3, 0x16);
    frame->x_14 = x + 0x94;
    frame->y_18 = y + 0x36;
    sprite_group_emit_menu_fourth(frame, 10.0f + payload->depth_74, payload->scale_78, 1.0f, 1.0f,
                payload->arg_80, payload->arg_7C);
    menu_draw_eight_digit_number(state->entry_08->text_10[6], x + 0xC3, y + 0x3A,
                10.0f + payload->depth_74, 0xFF201008, 0);

    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
