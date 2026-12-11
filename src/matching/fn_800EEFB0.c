typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct WorldmapHotspotsRefreshCamera {
    s32 page_00;
    char pad_04[0x34];
    s16 count_38;
    char pad_3A[0x314 - 0x3A];
    u8 flags_314[0x20];
} WorldmapHotspotsRefreshCamera;

extern WorldmapHotspotsRefreshCamera *worldmap_screen_state;
extern f32 worldmap_screen_hotspot_points[][0x1D][2];
extern u32 event_flag_bits[];
extern const f32 lbl_80349910;

void worldmap_hotspots_refresh(void)
{
    s32 page = worldmap_screen_state->page_00;
    f32 (*pair)[2];
    s16 row;
    s32 i;
    u32 id;
    u32 enabled;

    row = page <= 0 ? 0 : (s16)(page - 1);
    pair = worldmap_screen_hotspot_points[row];
    for (i = 0; i < 0x1D; pair++, i++) {
        worldmap_screen_state->flags_314[i] = 0;
        id = i + 0x500;
        enabled = event_flag_bits[id >> 5] & (1 << (id & 0x1F));
        enabled = enabled != 0;
        if (enabled) {
            if ((*pair)[0] >= lbl_80349910 && (*pair)[1] >= lbl_80349910) {
                worldmap_screen_state->flags_314[i] = 1;
                if (worldmap_screen_state->count_38 >= 0xF) {
                    if (i == 4) {
                        worldmap_screen_state->flags_314[i] = 0;
                    }
                    if (i == 3) {
                        worldmap_screen_state->flags_314[i] = 0;
                    }
                } else if (i == 0x1A) {
                    worldmap_screen_state->flags_314[i] = 0;
                }
                if (i == 5 && (event_flag_bits[0xC] & 0x08000000)) {
                    worldmap_screen_state->flags_314[i] = 0;
                }
            }
        }
    }
}
