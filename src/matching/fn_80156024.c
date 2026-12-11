typedef signed int s32;

typedef struct ShipRouteSegmentReleaseSlot {
    char pad_00[0x08];
    void *payload_08;
} ShipRouteSegmentReleaseSlot;

extern ShipRouteSegmentReleaseSlot ship_live_route_table[0x20];
extern void *ship_lane_stores[2];
extern void *route_owners[2];
extern void *ship_channel_flags;
extern s32 ship_next_id_range;

extern void arena_free_list0_clone(void *payload);
extern void ship_subsystem_hook_shutdown_empty(void);
extern void ship_sound_hook_shutdown_empty(void);
extern void ship_sound_bank_free_state(void);
extern void ship_model_loader_release_path(void);
extern void ship_association_array_free(void);
extern void ship_camera_blocks_free(void);
extern void ship_timed_queue_free(void);
extern void ship_hit_cells_free(void);
extern void ship_shared_table_release(void);
extern void field_index_free(void);

static inline void release_route_resources(void)
{
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (ship_live_route_table[i].payload_08 != 0) {
            arena_free_list0_clone(ship_live_route_table[i].payload_08);
        }
        ship_live_route_table[i].payload_08 = 0;
    }
    ship_subsystem_hook_shutdown_empty();
    ship_sound_hook_shutdown_empty();
    ship_sound_bank_free_state();
    ship_next_id_range = 50000;
    arena_free_list0_clone(ship_lane_stores[0]);
    arena_free_list0_clone(ship_lane_stores[1]);
    for (i = 0; i < 2; i++) {
        arena_free_list0_clone(route_owners[i]);
    }
    ship_model_loader_release_path();
    ship_association_array_free();
    ship_camera_blocks_free();
    ship_timed_queue_free();
    ship_hit_cells_free();
    arena_free_list0_clone(ship_channel_flags);
    ship_shared_table_release();
    field_index_free();
}

void ship_route_segment_release(void)
{
    release_route_resources();
}
