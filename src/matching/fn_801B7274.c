typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern s8 script_byte_variables[];
extern char lbl_802B8F70[];
extern char lbl_802B8F94[];
extern char *lbl_802EBF7C[];
extern void *lbl_802EBFBC[];

extern char *fn_8025F120(char *dst, const char *src);
extern void text_queue_at_position(s16 x, s16 y, char *data);
extern void text_queue_number(s32 arg0, s32 arg1, void *data, s32 arg3);

void wanted_list_draw_poster_text(s16 x, s16 y, s32 arg2, s32 arg3, s16 index)
{
    char data[0x14];

    switch (script_byte_variables[index + 0x64]) {
    case 0:
        fn_8025F120(data, lbl_802B8F94);
        break;
    case 1:
    case 2:
        fn_8025F120(data, lbl_802EBF7C[index]);
        break;
    case 3:
        if (index != 5) {
            fn_8025F120(data, lbl_802EBF7C[index]);
        } else {
            fn_8025F120(data, lbl_802B8F70);
        }
        break;
    }

    text_queue_at_position(x, y, data);
    text_queue_number(arg2, arg3, lbl_802EBFBC[index], 0xC005);
}
