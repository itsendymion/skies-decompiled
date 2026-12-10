typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

void ninja_records_copy_first_word(u8 *src, u8 *dst, s32 count, s16 selector) {
    u8 *bulk_src;
    u8 *bulk_dst;
    s16 copied;
    s16 i;
    s32 limit;

    if (selector < 0) {
        copied = 0;
        if ((s16)count <= 0) {
            return;
        }

        limit = count - 8;
        if ((s16)count > 8) {
            bulk_src = src;
            bulk_dst = dst;
            while (copied < (s16)limit) {
                *(u32 *)(bulk_dst + 0x000) = *(u32 *)(bulk_src + 0x000);
                *(u32 *)(bulk_dst + 0x034) = *(u32 *)(bulk_src + 0x034);
                *(u32 *)(bulk_dst + 0x068) = *(u32 *)(bulk_src + 0x068);
                *(u32 *)(bulk_dst + 0x09C) = *(u32 *)(bulk_src + 0x09C);
                *(u32 *)(bulk_dst + 0x0D0) = *(u32 *)(bulk_src + 0x0D0);
                *(u32 *)(bulk_dst + 0x104) = *(u32 *)(bulk_src + 0x104);
                *(u32 *)(bulk_dst + 0x138) = *(u32 *)(bulk_src + 0x138);
                *(u32 *)(bulk_dst + 0x16C) = *(u32 *)(bulk_src + 0x16C);
                bulk_src += 0x1A0;
                bulk_dst += 0x1A0;
                copied += 8;
            }
        }

        {
            u8 *tail_src;
            u8 *tail_dst;
            s32 offset;

            tail_src = src;
            tail_dst = dst;
            offset = copied * 0x34;
            tail_src += offset;
            tail_dst += offset;
            while (copied < (s16)count) {
                *(u32 *)tail_dst = *(u32 *)tail_src;
                tail_src += 0x34;
                tail_dst += 0x34;
                copied++;
            }
        }
        return;
    }

    i = 0;
    while (i < (s16)count) {
        if (selector == i) {
            *(u32 *)dst = *(u32 *)src;
        } else {
            *(u32 *)dst |= 8;
        }
        src += 0x34;
        dst += 0x34;
        i++;
    }
}
