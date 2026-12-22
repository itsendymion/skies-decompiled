typedef signed int s32;
typedef signed char s8;

typedef struct WarpHeadNameParseRecord {
    s32 first_00;
    s32 second_04;
    s8 letter_08;
} WarpHeadNameParseRecord;

extern s8 party_member_join_message[];

extern void debug_print_compiled_out(s8 *format, ...);
extern s32 fn_8025F2B4(s8 *text, s8 **end, s32 base);

void warp_head_name_parse(WarpHeadNameParseRecord *record, s8 *cursor)
{
    s8 *messages = party_member_join_message;
    s8 *text = cursor;
    if (*cursor != 'M' && *cursor != 'm') {
        debug_print_compiled_out(messages + 0xC0, text);
    }
    cursor++;
    if (*cursor != 'E' && *cursor != 'e') {
        debug_print_compiled_out(messages + 0xC0, text);
    }
    cursor++;
    record->first_00 = record->second_04 = fn_8025F2B4(cursor, &cursor, 10);
    if (record->second_04 < 0 || record->second_04 > 599) {
        debug_print_compiled_out(messages + 0xE4, text);
    }
    record->letter_08 = text[5];
    if (record->letter_08 >= 'A' && record->letter_08 <= 'Z') {
        record->letter_08 += 0x20;
    } else if (record->letter_08 < 'a' || record->letter_08 > 'z') {
        debug_print_compiled_out(messages + 0x108, text);
    }
}
