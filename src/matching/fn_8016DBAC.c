typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct WorldMapMarkCellsExploredGrid {
    f32 origin_x;
    f32 origin_y;
    f32 scale_x;
    f32 scale_y;
    f32 wrap_x;
    f32 wrap_y;
} WorldMapMarkCellsExploredGrid;

typedef struct WorldMapMarkCellsExploredCell {
    s32 x;
    s32 y;
} WorldMapMarkCellsExploredCell;

typedef struct WorldMapMarkCellsExploredPosition {
    f32 x;
    f32 y;
    f32 z;
} WorldMapMarkCellsExploredPosition;

extern u8 script_byte_variables[];
extern u32 event_flag_bits[];
extern WorldMapMarkCellsExploredGrid worldmap_cell_grids[3];
extern u16 worldmap_zoom1_reveal_mask[12];

extern void world_map_grid_cell_at(WorldMapMarkCellsExploredCell *output, WorldMapMarkCellsExploredGrid *grid, f32 x, f32 y);

/* Sets the explored flag (event bit 0x520 + y * 14 + x) of a 14x12 map cell. */
static inline void reveal_cell(s32 x, s32 y)
{
    if ((u32)x < 14 && (u32)y < 12) {
        u32 bit = x + y * 14 + 0x520;

        event_flag_bits[bit >> 5] |= 1 << (bit & 31);
    }
}

/* Marks the map cells under a position and its four corner offsets explored.
   On the zoom-1 map, before story bit 0x200000 of word 0x31 is set, only the
   cells that worldmap_zoom1_reveal_mask marks as land are revealed. */
void world_map_mark_cells_explored(WorldMapMarkCellsExploredCell *cell, WorldMapMarkCellsExploredPosition *position)
{
    u32 zoom = *(s8 *)&script_byte_variables[0x30];
    WorldMapMarkCellsExploredGrid *grid;
    f32 dz;
    f32 dx;
    WorldMapMarkCellsExploredCell corner;

    if (zoom >= 3) {
        zoom = 2;
    }
    grid = &worldmap_cell_grids[zoom];
    dx = grid->scale_x / 8.0f;
    dz = grid->scale_y / 8.0f;
    world_map_grid_cell_at(cell, grid, position->x, position->z);
    if (zoom != 1 || (event_flag_bits[0x31] & 0x200000)) {
        /* The current cell is revealed with an inline copy of reveal_cell. */
        {
            u32 x = cell->x;
            u32 y = cell->y;

            if (x < 14 && y < 12) {
                u32 bit = x + y * 14 + 0x520;

                event_flag_bits[bit >> 5] |= 1 << (bit & 31);
            }
        }
        world_map_grid_cell_at(&corner, grid, position->x + dx, position->z + dz);
        if (cell->x != corner.x || cell->y != corner.y) {
            reveal_cell(corner.x, corner.y);
        }
        world_map_grid_cell_at(&corner, grid, position->x - dx, position->z + dz);
        if (cell->x != corner.x || cell->y != corner.y) {
            reveal_cell(corner.x, corner.y);
        }
        world_map_grid_cell_at(&corner, grid, position->x + dx, position->z - dz);
        if (cell->x != corner.x || cell->y != corner.y) {
            reveal_cell(corner.x, corner.y);
        }
        world_map_grid_cell_at(&corner, grid, position->x - dx, position->z - dz);
        if (cell->x != corner.x || cell->y != corner.y) {
            reveal_cell(corner.x, corner.y);
        }
    } else {
        if ((u32)cell->x < 14 && (u32)cell->y < 12 && (worldmap_zoom1_reveal_mask[cell->y] & (1 << cell->x))) {
            reveal_cell(cell->x, cell->y);
        }
        world_map_grid_cell_at(&corner, grid, position->x + dx, position->z + dz);
        if ((u32)corner.x < 14 && (u32)corner.y < 12 && (cell->x != corner.x || cell->y != corner.y) &&
            (worldmap_zoom1_reveal_mask[corner.y] & (1 << corner.x))) {
            reveal_cell(corner.x, corner.y);
        }
        world_map_grid_cell_at(&corner, grid, position->x - dx, position->z + dz);
        if ((u32)corner.x < 14 && (u32)corner.y < 12 && (cell->x != corner.x || cell->y != corner.y) &&
            (worldmap_zoom1_reveal_mask[corner.y] & (1 << corner.x))) {
            reveal_cell(corner.x, corner.y);
        }
        world_map_grid_cell_at(&corner, grid, position->x + dx, position->z - dz);
        if ((u32)corner.x < 14 && (u32)corner.y < 12 && (cell->x != corner.x || cell->y != corner.y) &&
            (worldmap_zoom1_reveal_mask[corner.y] & (1 << corner.x))) {
            reveal_cell(corner.x, corner.y);
        }
        world_map_grid_cell_at(&corner, grid, position->x - dx, position->z - dz);
        if ((u32)corner.x < 14 && (u32)corner.y < 12 && (cell->x != corner.x || cell->y != corner.y) &&
            (worldmap_zoom1_reveal_mask[corner.y] & (1 << corner.x))) {
            reveal_cell(corner.x, corner.y);
        }
    }
}
