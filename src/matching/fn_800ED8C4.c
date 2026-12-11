typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct WorldmapRegionCodeAtPlayerOwner {
    u8 pad_00[0x38];
    f32 x_38;
    u8 pad_3C[4];
    f32 z_40;
} WorldmapRegionCodeAtPlayerOwner;

extern WorldmapRegionCodeAtPlayerOwner *player_actor;
extern s8 script_byte_variables[];

extern const f32 lbl_803498C8;
extern const f32 lbl_803498CC;
extern const f32 lbl_803498D0;
extern const f32 lbl_803498D4;
extern const f32 lbl_803498D8;
extern const f32 lbl_803498DC;
extern const f32 lbl_803498E0;
extern const f32 lbl_803498E4;
extern const f32 lbl_803498E8;
extern const f32 lbl_803498EC;
extern const f32 lbl_803498F0;
extern const f32 lbl_803498F4;
extern const f32 lbl_803498F8;

extern s32 worldmap_cell_state_at(u8 *table, s32 route, f32 x, f32 y);

s32 worldmap_region_code_at_player(u8 *table)
{
    s8 codes[15] = {0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43,
                    0x44, 0x45, 0x46, 0x47, 0x4A, 0x49, 0x48};
    s32 mode = script_byte_variables[0x30];
    f32 z;
    f32 x;
    f32 x_origin;
    f32 z_origin;
    f32 adjusted;
    f32 scale;
    s32 x_index;
    s32 z_index;
    s32 result;

    switch (mode) {
    case 0:
        scale = lbl_803498C8;
        x_origin = lbl_803498CC;
        z_origin = lbl_803498D0;
        break;
    case 1:
        scale = lbl_803498D4;
        x_origin = lbl_803498D8;
        z_origin = lbl_803498DC;
        break;
    case 2:
        scale = lbl_803498E0;
        x_origin = lbl_803498E4;
        z_origin = lbl_803498DC;
        break;
    default:
        return -1;
    }

    z = player_actor->z_40;
    x = player_actor->x_38;
    adjusted = z;
    if (mode == 2 && z < lbl_803498E8 && z > lbl_803498EC) {
        adjusted = lbl_803498F0 + (lbl_803498F0 + z);
    }

    x_index = (s32)((x_origin - (x / scale - lbl_803498F4)) - lbl_803498F8);
    z_index = (s32)((z_origin - (adjusted / scale - lbl_803498F4)) - lbl_803498F4);

    if (mode == 2) {
        if (x_index < 0x24) {
            x_index = 0x24;
        } else if (x_index > 0x1E4) {
            x_index = 0x1E4;
        }
        if (z_index < 0x34) {
            z_index = 0x34;
        } else if (z_index > 0x1B4) {
            z_index = 0x1B4;
        }
    }

    result = worldmap_cell_state_at(table, mode, (f32)x_index, (f32)z_index);
    if (result < 0 || result >= 16) {
        return -1;
    }
    if (result == 15) {
        return codes[12];
    }
    return codes[result];
}
