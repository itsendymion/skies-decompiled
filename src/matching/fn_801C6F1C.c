typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AklzDecodeSliceLoader {
    s32 state_00;
    u8 pad_04[0x44];
    u8 *address_48;
    u8 pad_4C[0x10];
    u8 mode_5C;
    u8 step_5D;
    u8 pad_5E[2];
    s32 length_60;
    s32 position_64;
    s32 count_68;
    u32 index_6C;
    u8 *buffer_70;
    u32 fill_74;
    u8 *window_78;
    u8 low_7C;
    u8 high_7D;
    u8 value_7E;
    u8 pad_7F;
    u32 flags_80;
} AklzDecodeSliceLoader;

static inline s32 fn_801C6F1C_read(AklzDecodeSliceLoader *loader, u8 *out)
{
    if (loader->position_64 >= loader->length_60) {
        return 0;
    }
    loader->index_6C &= ((u32)-1 >> 15);
    *out = loader->buffer_70[loader->index_6C++];
    loader->position_64++;
    return 1;
}

void aklz_decode_slice(AklzDecodeSliceLoader *loader)
{
    u8 value;
    u32 flags;
    s32 ok;
    s32 k;
    s32 offset;
    s32 length;
    u8 *output;

    output = loader->address_48;
    for (;;) {
        switch (loader->step_5D) {
        case 1:
            flags = loader->flags_80 >> 1;
            loader->flags_80 = flags;
            if ((flags & 0x100) == 0) {
                ok = fn_801C6F1C_read(loader, &value);
                if (ok == 0) {
                    loader->state_00 = 4;
                    loader->step_5D = 0;
                    return;
                }
                loader->flags_80 = value | 0xFF00;
                if (loader->flags_80 & 1) {
                    loader->step_5D = 2;
                } else {
                    loader->step_5D = 3;
                }
                if (loader->index_6C >= 0x20000) {
                    loader->mode_5C = 6;
                    return;
                }
                break;
            }
            if (loader->flags_80 & 1) {
                loader->step_5D = 2;
            } else {
                loader->step_5D = 3;
            }
            break;
        case 2:
            ok = fn_801C6F1C_read(loader, &value);
            if (ok == 0) {
                loader->state_00 = 4;
                loader->step_5D = 0;
                return;
            }
            output[loader->count_68++] = value;
            loader->window_78[loader->fill_74++] = value;
            loader->fill_74 &= ((u32)-1 >> 20);
            loader->step_5D = 1;
            if (loader->index_6C >= 0x20000) {
                loader->mode_5C = 6;
                return;
            }
            break;
        case 3:
            ok = fn_801C6F1C_read(loader, &loader->low_7C);
            if (ok == 0) {
                loader->state_00 = 4;
                loader->step_5D = 0;
                return;
            }
            loader->step_5D = 4;
            if (loader->index_6C >= 0x20000) {
                loader->mode_5C = 6;
                return;
            }
        case 4:
            ok = fn_801C6F1C_read(loader, &loader->high_7D);
            if (ok == 0) {
                loader->state_00 = 4;
                loader->step_5D = 0;
                return;
            }
            offset = loader->low_7C | ((loader->high_7D & 0xF0) << 4);
            length = (loader->high_7D & 0x0F) + 2;
            for (k = 0; k <= length; k++) {
                value = loader->window_78[(offset + k) & ((u32)-1 >> 20)];
                output[loader->count_68++] = value;
                loader->window_78[loader->fill_74++] = value;
                loader->fill_74 &= ((u32)-1 >> 20);
            }
            loader->step_5D = 1;
            if (loader->index_6C >= 0x20000) {
                loader->mode_5C = 6;
                return;
            }
            break;
        case 0:
            return;
        }
    }
}
