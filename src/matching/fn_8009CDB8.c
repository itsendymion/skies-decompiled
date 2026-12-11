typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct AmbientLevelsThreeSourcesActor {
    u8 pad_00[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
} AmbientLevelsThreeSourcesActor;

typedef struct AmbientLevelsThreeSourcesFlags {
    u8 pad_00[0x88];
    u32 flags_88;
} AmbientLevelsThreeSourcesFlags;

extern AmbientLevelsThreeSourcesActor *player_actor;
extern AmbientLevelsThreeSourcesFlags event_flag_bits;
extern const f32 lbl_80348D44;
extern const f32 lbl_80348D48;
extern const f32 lbl_80348D4C;
extern const f32 lbl_80348D50;
extern const f32 lbl_80348D54;

extern u32 music_field_song_handle(void);
extern void fn_8026DD4C(u32 handle, u8 track, s32 mode, s32 value);

static f32 ambient_source_tables[3] = { 5981.0f, -2596.0f, -89.0f };
static f32 lbl_802E0E24[3] = { 1007.0f, 2322.0f, 5489.0f };
static f32 lbl_802E0E30[3] = { 1503.0f, 1697.0f, 2605.0f };
static f32 lbl_802E0E3C[3] = { 2490.0f, 2327.0f, 1422.0f };
static f32 lbl_802E0E48[3] = { 1002.0f, 1131.0f, 1736.0f };
static f32 lbl_802E0E54[3] = { 1660.0f, 1551.0f, 948.0f };
static f32 lbl_802E0E60[36] = {
    2840.0f, 1800.0f, -6766.0f, 5981.0f, -2596.0f, -89.0f,
    -4800.0f, 600.0f, 4094.0f, 1007.0f, 2322.0f, 5489.0f,
    2150.0f, 1500.0f, 1300.0f, 1503.0f, 1697.0f, 2605.0f,
    1330.0f, 1500.0f, 2511.0f, 2490.0f, 2327.0f, 1422.0f,
    1433.0f, 1000.0f, 867.0f, 1002.0f, 1131.0f, 1736.0f,
    886.0f, 1000.0f, 1674.0f, 1660.0f, 1551.0f, 948.0f,
};

static inline void fn_8009cdb8_body(void)
{
    s32 i;
    u32 handle;
    f32 *far_z;
    f32 *far_x;
    f32 *near_z;
    f32 *near_x;
    f32 *z;
    f32 *x;
    f32 dx;
    f32 dz;
    f32 wrap;
    f32 volume;
    f32 ratio_z;
    s32 level;
    f32 one;
    f32 scale;
    f32 zero;
    f32 wrap_x;
    f32 wrap_z;

    handle = music_field_song_handle();
    if (handle == 0xFFFFFFFF) {
        return;
    }
    if (event_flag_bits.flags_88 & 0x40000) {
        return;
    }
    zero = lbl_80348D44;
    wrap_x = lbl_80348D48;
    wrap_z = lbl_80348D4C;
    scale = lbl_80348D54;
    x = ambient_source_tables;
    z = lbl_802E0E24;
    near_x = lbl_802E0E30;
    near_z = lbl_802E0E3C;
    far_x = lbl_802E0E48;
    far_z = lbl_802E0E54;
    for (i = 0; i < 3; i++, x++, z++, near_x++, near_z++, far_x++, far_z++) {
        dx = player_actor->x_38 - *x;
        if (dx < zero) {
            dx = -dx;
        }
        dz = player_actor->z_40 - *z;
        if (dz < zero) {
            dz = -dz;
        }
        wrap = wrap_x - dx;
        dx = dx < wrap ? dx : wrap;
        wrap = wrap_z - dz;
        dz = dz < wrap ? dz : wrap;
        if (dx > *near_x || dz > *near_z) {
            volume = 0.0f;
        } else if (dx < *far_x) {
            if (dz < *far_z) {
                volume = lbl_80348D50;
            } else {
                volume = lbl_80348D50 - (dz - *far_z) / *far_z;
            }
        } else if (dz < *far_z) {
            volume = lbl_80348D50 - (dx - *far_x) / *far_x;
        } else {
            dx -= *far_x;
            one = lbl_80348D50;
            dx /= *far_x;
            ratio_z = (dz - *far_z) / *far_z;
            if (dx > ratio_z) {
                ratio_z = dx;
            }
            volume = one - ratio_z;
        }
        level = (s32)(scale * volume);
        fn_8026DD4C(handle, (u8)(i + 12), 7, level);
        if (i == 2) {
            fn_8026DD4C(handle, (u8)(i + 15), 7, level);
        }
    }
}

void ambient_levels_three_sources(void)
{
    fn_8009cdb8_body();
}
