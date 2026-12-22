typedef signed char s8;
typedef signed int s32;

extern s8 *const save_place_names[];
extern s8 memory_card_format_slot_label_format[8];

extern s32 strlen(const s8 *text);
extern void fn_8025CB24(s8 *destination, s8 *format, ...);

void memory_card_format_slot_label(s32 slot, s32 index, s8 *out, s32 width)
{
    s8 *name;
    s8 *cursor;
    s32 length;
    s32 remaining;
    s32 i;

    name = save_place_names[index];

    length = strlen(name);
    remaining = width - 4;
    if (length < remaining) {
        fn_8025CB24(out, memory_card_format_slot_label_format, slot, name);
    } else {
        out[0] = '#';
        out[1] = slot + '0';
        out[2] = ' ';
        cursor = out + 3;
        for (i = 3; i < remaining - 1; i++, name++, cursor++) {
            if (*name == 0) {
                break;
            }
            *cursor = *name;
        }
        *cursor = 0;
    }
}
