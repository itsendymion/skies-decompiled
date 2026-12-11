typedef signed int s32;

typedef struct ShipLaneBuildingEntry {
    s32 unknown_00;
    void *first;
    void *second;
    char pad_0C[0x4C];
} ShipLaneBuildingEntry;

typedef struct ShipLaneBuildingList {
    s32 count;
    s32 unknown_04;
    ShipLaneBuildingEntry *entries;
} ShipLaneBuildingList;

typedef struct ShipLaneBuildingRoot {
    char pad_00[0x10];
    char *object;
} ShipLaneBuildingRoot;

extern ShipLaneBuildingRoot *route_owners[2];
extern char *ship_lane_table;
extern s32 ship_route_sources_applied;
extern void *ship_route_applied_values[2];
extern void *ship_route_pending_values[2];
extern ShipLaneBuildingList *ship_selected_route;

extern void ship_cells_find_change_boundaries(void *self);
extern s32 ship_resource_slots_refresh(void);
extern void ship_party_average_position(s32 index);
extern void ship_combine_channel_flags(s32 channel);
extern void ship_board_mark_range_lanes(s32 channel);
extern void ship_motion_channel_retarget(void *state, s32 channel, s32 reference, s32 slot);
extern void ship_lane_samples_for_route(void *state, s32 channel, s32 slot, void *source, void *second, void *first);

static inline void notify_channel0(void)
{
    s32 i;

    if (ship_selected_route != 0) {
        s32 count = ship_selected_route->count;
        for (i = 0; i < count; i++) {
            ship_motion_channel_retarget(ship_lane_table, 0, 1, i);
        }
    }
}

static inline void notify_channel1(void)
{
    s32 i;

    if (ship_selected_route != 0) {
        s32 count = ship_selected_route->count;
        for (i = 0; i < count; i++) {
            ship_motion_channel_retarget(ship_lane_table, 1, 0, i);
        }
    }
}

static inline void apply_pending_sources(void)
{
    if (ship_route_pending_values[0] != 0) {
        ship_route_applied_values[0] = ship_route_pending_values[0];
        if (ship_selected_route != 0) {
            ShipLaneBuildingEntry *entry;
            s32 count;
            s32 i;

            count = ship_selected_route->count;
            entry = ship_selected_route->entries;
            for (i = 0; i < count; i++, entry++) {
                ship_lane_samples_for_route(ship_lane_table, 0, i, ship_route_applied_values[0], entry->second, entry->first);
            }
            *(s32 *)(ship_lane_table + 0x211A0) = count;
        }
        ship_cells_find_change_boundaries(route_owners[0]->object + 0x38);
        ship_cells_find_change_boundaries(route_owners[0]->object + 0xE0);
        ship_route_pending_values[0] = 0;
        ship_route_sources_applied = 1;
    }

    if (ship_route_pending_values[1] != 0) {
        ship_route_applied_values[1] = ship_route_pending_values[1];
        if (ship_selected_route != 0) {
            ShipLaneBuildingEntry *entry;
            s32 count;
            s32 i;

            count = ship_selected_route->count;
            entry = ship_selected_route->entries;
            for (i = 0; i < count; i++, entry++) {
                ship_lane_samples_for_route(ship_lane_table, 1, i, ship_route_applied_values[1], entry->second, entry->first);
            }
            *(s32 *)(ship_lane_table + 0x42344) = count;
        }
        ship_route_pending_values[1] = 0;
        ship_cells_find_change_boundaries(route_owners[1]->object + 0x38);
        ship_cells_find_change_boundaries(route_owners[1]->object + 0xE0);
        ship_route_sources_applied = 1;
    }

    if (ship_route_sources_applied != 0 && ship_route_pending_values[0] == 0 && ship_route_pending_values[1] == 0) {
        ship_resource_slots_refresh();
        ship_party_average_position(0);
        ship_party_average_position(1);
        notify_channel0();
        notify_channel1();
        ship_board_mark_range_lanes(0);
        ship_board_mark_range_lanes(1);
        ship_combine_channel_flags(0);
        ship_combine_channel_flags(1);
        ship_route_sources_applied = 0;
    }
}

void ship_lane_building(void)
{
    apply_pending_sources();
}
