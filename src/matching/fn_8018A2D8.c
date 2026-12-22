typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef float f32;
extern const f32 lbl_8034B3C0, lbl_8034B3C4, lbl_8034B3C8, lbl_8034B3CC;
extern const f32 lbl_8034B3D0, lbl_8034B3D4;
extern const char status_detail_blank_text[4];
extern const char menu_empty_name[], level_max_next_text[];
extern const char *status_detail_labels[2];
extern void status_panel_fill_member_record(void *, u8, u8, u8, u8);
extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(u32);
extern void text_style_set_depth(f32);
extern void text_colour_stack_pop(int);
extern void *text_queue_at_position(s16, s16, const char *);
extern void menu_draw_eight_digit_number(f32 x, f32 y, f32 depth, int value, u32 color, int mode);
#define VALUE(offset) (*(int *)(detail + (offset)))
#define NUMBER(offset, dx, dy) menu_draw_eight_digit_number((f32)(x + (dx)), (f32)(y + (dy)), lbl_8034B3D4 + *(f32 *)(payload + 0x74), VALUE(offset), 0xFF201008U, 0)
#define TEXT(text, dx, dy) text_queue_at_position((s16)(x + (dx)), (s16)(y + (dy)), (text))

void status_panel_detail(u8 *payload)
{
    s16 x, y;
    u8 *detail = *(u8 **)(payload + 0xBC);
    f32 saved;
    if (*(f32 *)(payload + 0x28) > lbl_8034B3C0) {
        *(f32 *)(payload + 0x74) = lbl_8034B3C4 + (lbl_8034B3CC * (f32)(s8)detail[1] + lbl_8034B3C8);
    } else {
        *(f32 *)(payload + 0x74) = lbl_8034B3CC * (f32)(s8)detail[1] + lbl_8034B3C8;
    }
    status_panel_fill_member_record(detail, detail[3], detail[1], detail[2], detail[0]);
    x = (s16)*(f32 *)(payload + 0x2C);
    y = (s16)*(f32 *)(payload + 0x30);
    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF201008U);
    text_style_set_depth(lbl_8034B3D0 + (lbl_8034B3D4 + *(f32 *)(payload + 0x74)));
    switch ((s8)detail[2]) {
    case 0:
        switch ((s8)detail[1]) {
        case 0:
            NUMBER(0x60, 0x8B, 0xA);
            NUMBER(0x64, 0x10D, 0xA);
            NUMBER(0x68, 0x8B, 0x22);
            NUMBER(0x6C, 0x10D, 0x22);
            break;
        case 1:
            NUMBER(0x70, 0x8B, 0xA);
            NUMBER(0x74, 0x10D, 0xA);
            NUMBER(0x18, 0x8B, 0x22);
            break;
        case 2:
            NUMBER(0x78, 0x8B, 0xA);
            NUMBER(0x38, 0x8B, 0x22);
            break;
        case 3:
            TEXT(status_detail_labels[0], 0x1C, 6);
            TEXT(status_detail_labels[1], 0x1C, 0x1E);
            NUMBER(0x58, 0x110, 10);
            if ((s8)detail[4] != 99) {
                NUMBER(0x5C, 0x110, 0x22);
            } else {
                TEXT(level_max_next_text, 0xBC, 0x22);
            }
            break;
        }
        break;
    case 1:
        switch ((s8)detail[1]) {
        case 0:
            if (*(char **)(detail + 0x4C) != 0) {
                TEXT(*(char **)(detail + 0x4C), 0x32, 6);
            } else {
                TEXT(menu_empty_name, 0x32, 6);
            }
            if (*(char **)(detail + 0x50) != 0) {
                TEXT(*(char **)(detail + 0x50), 0x32, 30);
            } else {
                TEXT(menu_empty_name, 0x32, 30);
            }
            break;
        case 1:
            if (*(char **)(detail + 0x54) != 0) {
                TEXT(*(char **)(detail + 0x54), 0x32, 6);
            } else {
                TEXT(menu_empty_name, 0x32, 6);
            }
            break;
        case 2:
            NUMBER(0x8, 0x8B, 0xA);
            NUMBER(0x10, 0x10D, 0xA);
            NUMBER(0x18, 0x8B, 0x22);
            NUMBER(0x20, 0x10D, 0x22);
            break;
        case 3:
            NUMBER(0x28, 0x8B, 0xA);
            NUMBER(0x30, 0x10D, 0xA);
            NUMBER(0x38, 0x8B, 0x22);
            break;
        case 4:
            TEXT(status_detail_labels[0], 0x1C, 6);
            TEXT(status_detail_labels[1], 0x1C, 0x1E);
            NUMBER(0x58, 0x110, 10);
            if ((s8)detail[4] != 99) {
                NUMBER(0x5C, 0x110, 0x22);
            } else {
                TEXT(level_max_next_text, 0xBC, 0x22);
            }
            break;
        }
        break;
    case 2:
        switch ((s8)detail[1]) {
        case 0:
            NUMBER(0x80, 0x104, 10);
            if (VALUE(0x98) > 0) {
                NUMBER(0x98, 0x104, 0x22);
            } else {
                TEXT(status_detail_blank_text, 0xE0, 0x22);
            }
            break;
        case 1:
            NUMBER(0x84, 0x104, 10);
            if (VALUE(0x9C) > 0) {
                NUMBER(0x9C, 0x104, 0x22);
            } else {
                TEXT(status_detail_blank_text, 0xE0, 0x22);
            }
            break;
        case 2:
            NUMBER(0x88, 0x104, 10);
            if (VALUE(0xA0) > 0) {
                NUMBER(0xA0, 0x104, 0x22);
            } else {
                TEXT(status_detail_blank_text, 0xE0, 0x22);
            }
            break;
        case 3:
            NUMBER(0x8C, 0x104, 10);
            if (VALUE(0xA4) > 0) {
                NUMBER(0xA4, 0x104, 0x22);
            } else {
                TEXT(status_detail_blank_text, 0xE0, 0x22);
            }
            break;
        case 4:
            NUMBER(0x90, 0x104, 10);
            if (VALUE(0xA8) > 0) {
                NUMBER(0xA8, 0x104, 0x22);
            } else {
                TEXT(status_detail_blank_text, 0xE0, 0x22);
            }
            break;
        case 5:
            NUMBER(0x94, 0x104, 10);
            if (VALUE(0xAC) > 0) {
                NUMBER(0xAC, 0x104, 0x22);
            } else {
                TEXT(status_detail_blank_text, 0xE0, 0x22);
            }
            break;
        }
        break;
    }
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
