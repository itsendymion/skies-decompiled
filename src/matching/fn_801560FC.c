typedef unsigned int u32;
typedef unsigned long size_t;

typedef struct ShipRouteOwnersInitEntry {
    char pad_00[8];
    void *data_08;
} ShipRouteOwnersInitEntry;

extern void *route_owners[2];
extern void *ship_channel_flags;
extern void *ship_lane_table;
extern void *ship_lane_stores[2];
extern int ship_first_diagnostic;
extern int lbl_8034700C;
extern int ship_route_sources_applied;
extern void *ship_route_applied_values[2];
extern void *ship_route_pending_values[2];
extern int ship_next_id_range;
extern ShipRouteOwnersInitEntry ship_live_route_table[32];

extern void ship_roll_frame_effect_flags(void);
extern void field_index_allocate(void);
extern void ship_shared_table_allocate(void);
extern void *arena_allocate_counted_flagged_list0(int count, u32 size);
extern void ship_hit_cells_allocate(void);
extern void ship_timed_queue_allocate(void);
extern void ship_camera_blocks_allocate(void);
extern void ship_association_array_allocate(void);
extern void ship_model_loader_clear_state(void);
extern void ship_sound_bank_allocate_state(void);
extern void ship_pcm_stream_slot_reset(void);
extern void ship_subsystem_hook_init_empty(void);
extern void *memset(void *dest, int value, size_t count);

void ship_route_owners_init(void) {
    void **owner;
    int index;

    ship_roll_frame_effect_flags();
    ship_roll_frame_effect_flags();
    field_index_allocate();
    ship_shared_table_allocate();
    ship_channel_flags = arena_allocate_counted_flagged_list0(1, 0x200);
    ship_hit_cells_allocate();
    ship_timed_queue_allocate();
    ship_camera_blocks_allocate();
    ship_association_array_allocate();
    ship_model_loader_clear_state();

    index = 0;
    owner = route_owners;
    while (index < 2) {
        *owner = arena_allocate_counted_flagged_list0(1, 0x62C);
        index++;
        owner++;
    }

    ship_next_id_range = 0xC350;
    ship_first_diagnostic = 0;
    lbl_8034700C = 0;
    ship_sound_bank_allocate_state();
    ship_pcm_stream_slot_reset();
    ship_subsystem_hook_init_empty();

    ship_route_pending_values[0] = 0;
    ship_route_pending_values[1] = 0;
    ship_route_applied_values[0] = 0;
    ship_route_applied_values[1] = 0;

    {
        void *allocation = arena_allocate_counted_flagged_list0(1, 0x4234C);
        memset(allocation, 0, 0x4234C);
        ship_lane_stores[0] = allocation;
    }
    {
        void *allocation = arena_allocate_counted_flagged_list0(1, 0x4234C);
        memset(allocation, 0, 0x4234C);
        ship_lane_stores[1] = allocation;
    }

    ship_route_sources_applied = 0;
    ship_lane_table = ship_lane_stores[0];
    for (index = 0; index < 32; index++) {
        ship_live_route_table[index].data_08 = arena_allocate_counted_flagged_list0(1, 0x160);
    }
}
