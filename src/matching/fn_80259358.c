typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef s32 DSError;

typedef u8 ValidMemoryOptions;

enum {
    VALIDMEM_Readable = 0,
    VALIDMEM_Writeable = 1,
};

typedef struct memRange {
    u32 start;
    u32 end;
    s32 readable;
    s32 writeable;
} memRange;

extern memRange lbl_802DA000[1];

#pragma dont_inline on
DSError fn_80259358(const void *addr, u32 length,
                    ValidMemoryOptions readWriteable)
{
    DSError err = 0x700;
    const u8 *start;
    const u8 *end;
    s32 i;

    start = (const u8 *)addr;
    end = (const u8 *)addr + (length - 1);

    if (end < start)
        return 0x700;

    for (i = 0; i < (s32)(sizeof(lbl_802DA000) / sizeof(memRange)); i++) {
        if ((start <= (const u8 *)lbl_802DA000[i].end) &&
            (end >= (const u8 *)lbl_802DA000[i].start)) {
            if (((readWriteable == VALIDMEM_Readable) &&
                 !lbl_802DA000[i].readable) ||
                ((readWriteable == VALIDMEM_Writeable) &&
                 !lbl_802DA000[i].writeable)) {
                err = 0x700;
            } else {
                err = 0;

                if (start < (const u8 *)lbl_802DA000[i].start)
                    err = fn_80259358(
                        start,
                        (u32)((const u8 *)lbl_802DA000[i].start - start),
                        readWriteable);

                if ((err == 0) &&
                    (end > (const u8 *)lbl_802DA000[i].end))
                    err = fn_80259358(
                        (const u8 *)lbl_802DA000[i].end,
                        (u32)(end - (const u8 *)lbl_802DA000[i].end),
                        readWriteable);
            }

            break;
        }
    }

    return err;
}
#pragma dont_inline reset
