typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct TextDrawQueuedRecordValues {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0C;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1C;
    u32 value_20;
} TextDrawQueuedRecordValues;

typedef struct TextDrawQueuedRecordNode {
    u32 color_00;
    TextDrawQueuedRecordValues values_04;
    s32 mode_28;
    struct TextDrawQueuedRecordNode* next_2C;
    s16 command_count_30;
    u16 commands_32[];
} TextDrawQueuedRecordNode;

extern u32 text_last_record_colour;
extern u32 text_tev_colour1;
extern f32 text_pen_x;
extern f32 text_pen_y;
extern f32 text_pen_line_start_x;
extern f32 lbl_8034BF8C;
extern f32 lbl_8034BFA0;

extern void text_draw_queued_character(s32 command, f32* first, f32* second, f32* third);

void text_draw_queued_record(TextDrawQueuedRecordNode* node) {
    f32 result;
    TextDrawQueuedRecordValues values;
    u16* command;
    s32 command_count;

    if (text_last_record_colour != node->color_00) {
        u8* destination = (u8*)&text_tev_colour1;
        u8* source = (u8*)&text_last_record_colour;

        text_last_record_colour = node->color_00;
        destination[0] = source[1];
        destination[1] = source[2];
        destination[2] = source[3];
        destination[3] = source[0];
    }

    values = node->values_04;

    if (node->mode_28 == 0) {
        text_pen_line_start_x = ((f32*)&values)[0];
        text_pen_x = ((f32*)&values)[0];
        text_pen_y = ((f32*)&values)[1];
    } else {
        ((f32*)&values)[0] = text_pen_x;
        ((f32*)&values)[1] = text_pen_y;
    }

    command_count = node->command_count_30;
    command = node->commands_32;
    while (command_count > 0) {
        u16 code = *command;

        if (code == 0x000A) {
            ((f32*)&values)[1] += lbl_8034BF8C * ((f32*)&values)[4];
            ((f32*)&values)[0] = text_pen_line_start_x;
        } else if (code == 0x0020) {
            ((f32*)&values)[0] += lbl_8034BFA0 * ((f32*)&values)[3];
        } else if (code != 0xFFFF && code < 0x8890) {
            text_draw_queued_character(code, (f32*)&values.value_00,
                        (f32*)&values.value_00, &result);
        }

        command++;
        command_count--;
    }

    text_pen_x = ((f32*)&values)[0];
    text_pen_y = ((f32*)&values)[1];
}
