typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct BattleGridScanForTileWithFallbackVec {
    f32 x;
    f32 y;
    f32 z;
} BattleGridScanForTileWithFallbackVec;

typedef struct BattleGridScanForTileWithFallbackCell {
    s8 kind_00;
    u8 pad_01[3];
    s8 alternate_04;
} BattleGridScanForTileWithFallbackCell;

typedef struct BattleGridScanForTileWithFallbackInner {
    u8 pad_00[0x4C];
    BattleGridScanForTileWithFallbackCell *cell_4C;
} BattleGridScanForTileWithFallbackInner;

typedef struct BattleGridScanForTileWithFallbackObject {
    u8 pad_00[0x24];
    BattleGridScanForTileWithFallbackInner *inner_24;
} BattleGridScanForTileWithFallbackObject;

extern void battle_character_copy_position(BattleGridScanForTileWithFallbackVec *out, s8 kind);
extern s8 battle_grid_character_at(BattleGridScanForTileWithFallbackVec *position, s8 mode);
extern s32 battle_characters_on_opposite_sides(s8 kind, BattleGridScanForTileWithFallbackObject *object);

s32 battle_grid_scan_for_tile_with_fallback(BattleGridScanForTileWithFallbackObject *object, s8 alternate, s8 mode, s16 target, s16 width, s16 height)
{
    BattleGridScanForTileWithFallbackVec position;
    BattleGridScanForTileWithFallbackCell *cell;
    s32 kind;
    s8 id;
    s8 column;
    s8 row;
    f32 left;

    cell = object->inner_24->cell_4C;
    kind = (s8)cell->kind_00;
    if (kind == target) {
        return 0;
    }
    if (alternate != 0) {
        kind = cell->alternate_04;
    } else {
        kind = cell->kind_00;
    }
    battle_character_copy_position(&position, kind);
    position.x -= 15.0f * (f32)(width / 2);
    position.z -= 15.0f * (f32)(height / 2);
    left = position.x;
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            id = battle_grid_character_at(&position, 1);
            if (id >= 0 && id < 12 && id == target) {
                return 1;
            }
            position.x += 15.0f;
        }
        position.x = left;
        position.z += 15.0f;
    }
    switch (mode) {
    default:
        return 0;
    case 1:
        if (battle_characters_on_opposite_sides(target, object) == 0) {
            return 0;
        }
        break;
    case 2:
        if (battle_characters_on_opposite_sides(target, object) != 0) {
            return 0;
        }
        break;
    }
    return 1;
}
