typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct MapTextureCopyVisitedTypeData {
    s32 count;
    u32 params[16];
} MapTextureCopyVisitedTypeData;

typedef struct MapTextureCopyVisitedContainer {
    char pad_00[0x10];
    MapTextureCopyVisitedTypeData *type_data;
} MapTextureCopyVisitedContainer;

typedef struct MapTextureCopyVisitedTexture {
    char pad_00[0xC];
    u32 width;
} MapTextureCopyVisitedTexture;

typedef struct MapTextureCopyVisitedState {
    char pad_000[0x1C8];
    MapTextureCopyVisitedContainer *container;
    char pad_1CC[0x70];
    MapTextureCopyVisitedTexture *texture;
    char pad_240[0x20];
    u16 *dest;
    u16 *source;
} MapTextureCopyVisitedState;

/* One flag bit per 16x16 map cell, set by map_cells_mark_visited. */
extern u32 event_flag_bits[];

/* Halfword index of pixel (x, y) in a 4x4-tiled 16-bit texture of the given width. */
#define TILE_OFFSET(x, y, width) ((x) % 4 + (x) / 4 * 16 + (width) * 4 * ((y) / 4) + (y) % 4 * 4)

/*
 * Copies every enabled cell of the 16x16 map from the source image to the
 * destination image.  The cell flags start at parameter 16 of the state's type
 * data (0 when the list is shorter); each cell covers (width / 16) square pixels.
 */
void map_texture_copy_visited(MapTextureCopyVisitedState *state)
{
    MapTextureCopyVisitedTexture *texture;
    s32 column;
    s32 row;
    s32 x;
    s32 y;
    s32 size;
    u32 bit;
    u32 enabled;
    u32 offset;

    texture = state->texture;
    bit = state->container->type_data->count > 15 ? state->container->type_data->params[15] : 0;
    size = texture->width / 16;
    for (row = 0; row < 16; row++) {
        for (column = 0; column < 16; column++) {
            enabled = event_flag_bits[bit >> 5] & (1u << (bit & 31));
            enabled = enabled != 0;
            if (enabled) {
                for (y = 0; y < size; y++) {
                    for (x = 0; x < size; x++) {
                        offset = TILE_OFFSET(column * size + x, row * size + y, texture->width);
                        state->dest[offset] = state->source[offset];
                    }
                }
            }
            bit++;
        }
    }
}
