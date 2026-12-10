typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern const float lbl_80349054;
extern const float lbl_80349064;

extern void *field_record_find_from_file_twin(u16 id, s32 mode);

void camera_kind7_setup(u8 *object, u8 *config)
{
    u8 *resource;
    u8 *path_table;
    s32 value;

    resource = *(u8 **)(object + 0x108);
    if (resource != 0) {
        *(s16 *)(resource + 0x14) |= 0x8000;
    }

    *(float *)(object + 0x38) = lbl_80349054;
    *(float *)(object + 0x34) = lbl_80349054;
    *(float *)(object + 0x30) = lbl_80349054;
    *(float *)(object + 0x60) = lbl_80349054;
    *(float *)(object + 0x5C) = lbl_80349054;
    *(float *)(object + 0x58) = lbl_80349054;
    *(s32 *)(object + 0x11C) = 0;
    *(s32 *)(object + 0x110) = 0;
    *(s16 *)(object + 4) = 0;

    if ((*(s16 *)(config + 2) & 0x1000) != 0) {
        resource = (u8 *)field_record_find_from_file_twin(*(u16 *)(config + 0x60), 0);
        if (resource != 0) {
            if ((*(s16 *)(config + 2) & 8) == 0) {
                *(float *)(object + 0x64) = *(float *)(resource + 0x44);
                *(float *)(object + 0x68) = *(float *)(resource + 0x48);
                *(float *)(object + 0x6C) = *(float *)(resource + 0x4C);
            }

            if ((*(s16 *)(config + 2) & 0x20) == 0) {
                *(s32 *)(object + 0x78) = 0;
                *(s32 *)(object + 0x70) = 0;
                value = (s32)(lbl_80349064 * *(float *)(resource + 0x54));
                *(s32 *)(object + 0x74) = value;
            }

            path_table = *(u8 **)(resource + 0x1C);
            if (*(s32 *)path_table > *(s16 *)(config + 0x62)) {
                path_table += *(s16 *)(config + 0x62) * 4;
                value = *(s32 *)(path_table + 4);
            } else {
                value = 0;
            }
            *(s32 *)(object + 0x110) = value;

            if (*(u32 *)(object + 0x110) != 0) {
                *(float *)(object + 0x114) = lbl_80349054;
                *(float *)(object + 0x118) = *(float *)(config + 0x64);
                *(s16 *)(object + 4) = 5;
            }
        }
    }

    if ((*(s16 *)(config + 2) & 0x2000) != 0) {
        resource = (u8 *)field_record_find_from_file_twin(*(u16 *)(config + 0x68), 0);
        if (resource != 0) {
            if ((*(s16 *)(config + 2) & 2) == 0) {
                *(float *)(object + 0x0C) = *(float *)(resource + 0x44);
                *(float *)(object + 0x10) = *(float *)(resource + 0x48);
                *(float *)(object + 0x14) = *(float *)(resource + 0x4C);
            }

            if ((*(s16 *)(config + 2) & 0x200) != 0) {
                *(s32 *)(object + 0xD8) = *(u16 *)(config + 0x58);
            } else {
                value = (s32)(lbl_80349064 * *(float *)(resource + 0x54));
                *(s32 *)(object + 0xD8) = value;
            }

            path_table = *(u8 **)(resource + 0x1C);
            if (*(s32 *)path_table > *(s16 *)(config + 0x6A)) {
                path_table += *(s16 *)(config + 0x6A) * 4;
                value = *(s32 *)(path_table + 4);
            } else {
                value = 0;
            }
            *(s32 *)(object + 0x11C) = value;

            if (*(u32 *)(object + 0x11C) != 0) {
                *(float *)(object + 0x120) = lbl_80349054;
                *(float *)(object + 0x124) = *(float *)(config + 0x6C);
                *(s16 *)(object + 4) = 5;
            }
        }
    }

    *(float *)(object + 0x4C) = *(float *)(object + 0x64);
    *(float *)(object + 0x50) = *(float *)(object + 0x68);
    *(float *)(object + 0x54) = *(float *)(object + 0x6C);
    *(s32 *)(object + 0x40) = *(s32 *)(object + 0x70);
    *(s32 *)(object + 0x44) = *(s32 *)(object + 0x74);
    *(s32 *)(object + 0x48) = *(s32 *)(object + 0x78);
}
