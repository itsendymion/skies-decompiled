typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f80016234 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f80016234;

typedef struct Fn80016234State {
    s8 tile_00;
    u8 pad_01[3];
    s8 tile_04;
} Fn80016234State;

typedef struct Fn80016234Middle {
    u8 pad_00[0x4C];
    Fn80016234State *state_4C;
} Fn80016234Middle;

typedef struct Fn80016234Object {
    u8 pad_00[0x24];
    Fn80016234Middle *middle_24;
} Fn80016234Object;

extern const f32 lbl_8034826C;

extern void battle_character_copy_position(Vec3f80016234 *destination, s8 tile);
extern s8 battle_grid_character_at(Vec3f80016234 *position, s8 mode);

s32 battle_grid_scan_for_tile_at_side(Fn80016234Object *object, s8 side, s16 wanted, s16 width, s16 height)
{
    Vec3f80016234 position;
    Fn80016234State *state;
    s32 tile;
    f32 start_x;
    s8 column;
    s8 row;
    s8 id;

    state = object->middle_24->state_4C;
    if (side) {
        tile = state->tile_04;
    } else {
        tile = state->tile_00;
    }
    battle_character_copy_position(&position, tile);
    position.x -= lbl_8034826C * (f32)(width / 2);
    position.z -= lbl_8034826C * (f32)(height / 2);
    start_x = position.x;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            id = battle_grid_character_at(&position, 0);
            if (id >= 0 && id < 12 && id == wanted) {
                return 1;
            }
            position.x += lbl_8034826C;
        }
        position.x = start_x;
        position.z += lbl_8034826C;
    }
    return 0;
}
