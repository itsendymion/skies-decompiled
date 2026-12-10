typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;
typedef struct Header { u32 format; u16 width,height; } Header;
extern s32 texture_cache_error[];
extern void *block_copy_bytes(void *,const void *,u32);
static inline void reverse_word_in_place(u32 *word)
{
    u32 value = *word;
    *word = (value >> 24) | ((value >> 8) & 0xFF00)
        | ((value << 8) & 0xFF0000) | (value << 24);
}
static inline u16 reverse_half(u16 value)
{
    return ((value & 0x00FFu) << 8) | ((value & 0xFF00u) >> 8);
}
u32 *render_texture_walk_to_header(Header *header, u32 *id, u32 *stream)
{
    u32 tag;
    if (id) *id = 0xFFFFFFFF;
    do {
        tag = *stream;
        reverse_word_in_place(&tag);
        switch (tag) {
        case 0x54525650:
            block_copy_bytes(header,stream+2,8);
            stream += 4;
            reverse_word_in_place(&header->format);
            header->width = reverse_half(header->width);
            header->height = reverse_half(header->height);
            break;
        case 0x54525647:
            block_copy_bytes(header,stream+2,8);
            stream += 4;
            break;
        case 0x58494247: {
            u32 length = stream[1];
            reverse_word_in_place(&length);
            stream += 2;
            if (id) {
                u32 index = *stream;
                reverse_word_in_place(&index);
                *id = index;
            }
            stream += length / 4;
            break;
        }
        case 0x58494347: {
            u32 length = stream[1];
            reverse_word_in_place(&length);
            stream += 2;
            if (id) *id = *stream;
            stream += length / 4;
            break;
        }
        case 0x47424958: {
            u32 *start;
            u32 count;
            u32 i;
            /* Read the length at word five and return to the chunk start.
               The rewind accounts for retail's zero net cursor step at 802988F0. */
            stream += 5;
            count = (*stream++ + 24) / 4;
            start = (stream -= 6);
            for (i = 0; i < count; stream++,i++) {
                reverse_word_in_place(stream);
            }
            stream = start;
            break;
        }
        default:
            texture_cache_error[2] = 4;
            return 0;
        }
    } while (tag != 0x54525650 && tag != 0x54525647);
    return stream;
}
