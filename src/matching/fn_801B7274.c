typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern s8 script_byte_variables[];
extern char wanted_unnamed_text[];
extern char wanted_blank_name_text[];
extern char *wanted_names[];
extern void *wanted_poster_numbers[];

extern char *fn_8025F120(char *dst, const char *src);
extern void text_queue_at_position(s16 x, s16 y, char *data);
extern void text_queue_number(s32 arg0, s32 arg1, void *data, s32 arg3);

void wanted_list_draw_poster_text(s16 x, s16 y, s32 arg2, s32 arg3, s16 index)
{
    char data[0x14];

    switch (script_byte_variables[index + 0x64]) {
    case 0:
        fn_8025F120(data, wanted_blank_name_text);
        break;
    case 1:
    case 2:
        fn_8025F120(data, wanted_names[index]);
        break;
    case 3:
        if (index != 5) {
            fn_8025F120(data, wanted_names[index]);
        } else {
            fn_8025F120(data, wanted_unnamed_text);
        }
        break;
    }

    text_queue_at_position(x, y, data);
    text_queue_number(arg2, arg3, wanted_poster_numbers[index], 0xC005);
}
