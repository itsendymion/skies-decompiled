typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

u32 text_read_character_code(u8 **cursor) {
    u32 result;
    u8 lead;
    s8 trail;

    lead = **cursor;
    result = lead;
    if (lead < 0x80) {
        (*cursor)++;
    } else if (lead >= 0x81 && lead <= 0x98) {
        (*cursor)++;
        trail = **cursor;
        result = (u32)(((u16)lead << 8) | (u8)trail);
        (*cursor)++;
    } else {
        result = 0x8197;
    }
    return result;
}
