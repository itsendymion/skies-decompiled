typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AklzDecodeFileSyncLoader {
    u8 pad_00[0x48];
    u8 *address_48;
    u8 pad_4C[0x1C];
    s32 count_68;
    u8 pad_6C[8];
    s32 fill_74;
    u8 *window_78;
    u8 pad_7C[4];
    u32 flags_80;
} AklzDecodeFileSyncLoader;

extern s32 aklz_next_byte_sync(AklzDecodeFileSyncLoader *loader, u8 *out);

void aklz_decode_file_sync(AklzDecodeFileSyncLoader *loader)
{
    u8 *output;
    u8 value;
    u8 low;
    u8 high;
    u32 flags;
    s32 position;
    s32 k;
    s32 length;

    output = loader->address_48;
    for (;;) {
        flags = loader->flags_80 >> 1;
        loader->flags_80 = flags;
        if ((flags & 0x100) == 0) {
            if (aklz_next_byte_sync(loader, &value) == 0) {
                return;
            }
            loader->flags_80 = value | 0xFF00;
        }
        if (loader->flags_80 & 1) {
            if (aklz_next_byte_sync(loader, &value) == 0) {
                return;
            }
            output[loader->count_68++] = value;
            loader->window_78[loader->fill_74++] = value;
            loader->fill_74 &= 0xFFF;
        } else {
            if (aklz_next_byte_sync(loader, &low) == 0) {
                return;
            }
            if (aklz_next_byte_sync(loader, &high) == 0) {
                return;
            }
            position = low | ((high & 0xF0) << 4);
            length = (high & 0x0F) + 2;
            for (k = 0; k <= length; k++) {
                value = loader->window_78[(position + k) & 0xFFF];
                output[loader->count_68++] = value;
                loader->window_78[loader->fill_74++] = value;
                loader->fill_74 &= 0xFFF;
            }
        }
    }
}
