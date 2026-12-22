typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
typedef double f64;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
typedef f32 Mtx44[4][4];

typedef struct TitleTextRadialLayoutEntry {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} TitleTextRadialLayoutEntry;

typedef struct TitleTextRadialLayoutReference {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} TitleTextRadialLayoutReference;

extern void *battle_menu_sprites;

extern void render_matrix_set_identity(Mtx44 matrix);
extern void render_matrix_rotate_about_axis(Mtx44 matrix, Vec3f *axis, s32 angle);
extern void render_matrix_transform_point(Mtx44 matrix, Vec3f *input, Vec3f *output);
extern TitleTextRadialLayoutReference *sprite_file_find_group(void *resource, s32 id);

#define ANGLE(degrees) (182.04445f * (degrees))

static inline s32 fn_800277F4_units(f64 angle)
{
    return (s32)angle;
}

#define STORE_ANGLE(index, degrees) \
    angle = ANGLE(degrees); \
    angles[index] = (f32)(s32)angle

void title_text_radial_layout(TitleTextRadialLayoutEntry **entries, s32 count, f32 *angles)
{
    Mtx44 matrix;
    Vec3f source;
    Vec3f result;
    Vec3f axis;
    s32 i;
    s32 pass;
    f32 angle;
    s32 last;

    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    for (i = 0; i < count; i++) {
        source.x = 67.0f;
        source.y = -46.0f;
        source.z = 0.0f;
        render_matrix_set_identity(matrix);
        render_matrix_rotate_about_axis(matrix, &axis, (s32)ANGLE(-30.0f * (f32)i));
        render_matrix_transform_point(matrix, &source, &result);
        entries[i]->x_14 = (result.x - source.x) + sprite_file_find_group(battle_menu_sprites, 0xB)->x_14;
        entries[i]->y_18 = (result.y - source.y) + sprite_file_find_group(battle_menu_sprites, 0xB)->y_18;
    }

    STORE_ANGLE(0, 0.0f);
    STORE_ANGLE(1, -180.0f);
    STORE_ANGLE(2, -360.0f);
    STORE_ANGLE(3, -540.0f);
    STORE_ANGLE(4, -720.0f);
    STORE_ANGLE(5, -900.0f);
    STORE_ANGLE(6, -1080.0f);

    for (pass = 0; pass < 3; pass++) {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        for (i = 0; i < count; i++) {
            source.x = (19.0f + entries[i]->x_14) - 102.0f;
            source.y = (19.0f + entries[i]->y_18) - 381.0f;
            source.z = 0.0f;
            render_matrix_set_identity(matrix);
            render_matrix_rotate_about_axis(matrix, &axis, (s32)ANGLE(30.0f));
            render_matrix_transform_point(matrix, &source, &result);
            entries[i]->x_14 = 102.0f + (result.x - 19.0f);
            entries[i]->y_18 = 381.0f + (result.y - 19.0f);
        }
        STORE_ANGLE(0, -180.0f);
        STORE_ANGLE(1, -360.0f);
        STORE_ANGLE(2, -540.0f);
        STORE_ANGLE(3, -720.0f);
        STORE_ANGLE(4, -900.0f);
        STORE_ANGLE(5, -1080.0f);
        angle = ANGLE(-1260.0f);
        last = fn_800277F4_units(angle);
        angles[6] = (f32)last;
    }
}
