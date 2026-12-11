typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipRouteEntriesRegisterGroupData {
    s32 count_00;
    u8 pad_04[0x38];
    s32 value_3C;
} ShipRouteEntriesRegisterGroupData;

typedef struct ShipRouteEntriesRegisterGroup {
    u8 pad_00[0x10];
    ShipRouteEntriesRegisterGroupData *data_10;
} ShipRouteEntriesRegisterGroup;

typedef struct ShipRouteEntriesRegisterRoute {
    u8 pad_000[0x17A];
    u16 field_17A;
    u8 pad_17C[0x4C];
    ShipRouteEntriesRegisterGroup *group_1C8;
} ShipRouteEntriesRegisterRoute;

typedef struct ShipRouteEntriesRegisterTask {
    u8 pad_00[0x24];
    ShipRouteEntriesRegisterRoute *route_24;
} ShipRouteEntriesRegisterTask;

typedef struct ShipRouteEntriesRegisterEntry {
    ShipRouteEntriesRegisterTask *task_00;
    s16 field_04;
    s32 field_08;
    s32 field_0C;
    s32 index_10;
} ShipRouteEntriesRegisterEntry;

typedef struct ShipRouteEntriesRegisterRecord {
    s32 value_00;
    u32 key_04;
} ShipRouteEntriesRegisterRecord;

typedef struct ShipRouteEntriesRegisterInput {
    s32 field_00;
    s32 field_04;
    s16 slot;
    s32 field_0C;
    s32 field_10;
} ShipRouteEntriesRegisterInput;

typedef struct ShipRouteEntriesRegisterShipRecord {
    u8 pad_00[0x14];
    s32 field_14;
    s32 field_18;
    u8 pad_1C[0xF0];
} ShipRouteEntriesRegisterShipRecord;

typedef struct ShipRouteEntriesRegisterShipState {
    u8 pad_000[0x24C];
    s32 field_24C;
    s32 field_250;
} ShipRouteEntriesRegisterShipState;

extern u8 party_route[];
extern u8 script_byte_variables[];
extern ShipRouteEntriesRegisterTask *player_task;
extern ShipRouteEntriesRegisterRoute *player_actor;
extern ShipRouteEntriesRegisterEntry ship_crew_entries[];
extern s32 ship_crew_entry_count;
extern s32 ship_route_auxiliary_values[];
extern ShipRouteEntriesRegisterRecord ship_route_records[];
extern s32 ship_route_record_count;
extern s32 ship_route_entries_pending;

extern ShipRouteEntriesRegisterTask *field_record_spawned_object(s32 identifier);
extern void camera_view_request_start(u8 value);
extern void ship_summary_refresh_with_values(s32 count, s32 *values);
extern ShipRouteEntriesRegisterShipRecord *ship_side_records(void);
extern ShipRouteEntriesRegisterShipState *ship_party_record(void);
extern void ship_shared_model_load(void);
extern void ship_gauge_window_create(ShipRouteEntriesRegisterInput *input);
extern void ship_party_menu_reset(void);
extern void ship_hud_tasks_create(void);

static inline s32 route_auxiliary(ShipRouteEntriesRegisterRoute *route) {
    ShipRouteEntriesRegisterGroupData *data = route->group_1C8->data_10;

    if (data->count_00 > 0xE) {
        return data->value_3C;
    }
    return 0;
}

static inline s32 find_record_value(u32 key) {
    s32 value = 0;
    s32 i;

    for (i = 0; i < ship_route_record_count; i++) {
        if (ship_route_records[i].key_04 == key) {
            value = ship_route_records[i].value_00;
            break;
        }
    }
    return value;
}

/* Second copy of find_record_value for the idle-route branch. Matching note: retail colours the
 * two inlined lookups differently (value below the index here, above it in the active branch),
 * which one shared helper cannot reproduce. */
static inline s32 find_idle_record_value(u32 key) {
    s32 i;
    s32 value = 0;

    for (i = 0; i < ship_route_record_count; i++) {
        if (ship_route_records[i].key_04 == key) {
            value = ship_route_records[i].value_00;
            break;
        }
    }
    return value;
}

void ship_route_entries_register(void) {
    u32 ready;
    s32 count;
    s32 i;
    ShipRouteEntriesRegisterShipRecord *records;
    ShipRouteEntriesRegisterShipState *state;
    ShipRouteEntriesRegisterInput input;

    ready = *(s32 *)(party_route + 4) >= 500;
    if (ready == 0) {
        return;
    }
    script_byte_variables[0x10B] = 0;
    player_task = field_record_spawned_object(0);
    player_actor = player_task->route_24;
    camera_view_request_start(0);

    count = 0;
    for (i = 0; i < ship_crew_entry_count; i++) {
        ShipRouteEntriesRegisterRoute *route = ship_crew_entries[i].task_00->route_24;

        if (route->field_17A != 0) {
            ship_route_auxiliary_values[count] = route_auxiliary(route);
            ship_crew_entries[i].index_10 = count;
            count++;
        } else {
            ship_crew_entries[i].index_10 = route_auxiliary(route);
        }
    }
    ship_summary_refresh_with_values(count, ship_route_auxiliary_values);
    records = ship_side_records();
    state = ship_party_record();
    ship_shared_model_load();

    count = 0;
    for (i = 0; i < ship_crew_entry_count; i++) {
        if (ship_crew_entries[i].task_00->route_24->field_17A != 0) {
            input.slot = count + 1;
            input.field_00 = find_record_value(ship_crew_entries[i].task_00->route_24->field_17A);
            input.field_04 = 0;
            input.field_0C = records[ship_crew_entries[i].index_10].field_14;
            ship_crew_entries[i].field_0C = input.field_0C;
            input.field_10 = records[ship_crew_entries[i].index_10].field_18;
            ship_crew_entries[i].field_08 = input.field_10;
            ship_crew_entries[i].field_04 = 0;
            ship_gauge_window_create(&input);
            count++;
        } else {
            input.slot = 0;
            input.field_00 = find_idle_record_value(ship_crew_entries[i].task_00->route_24->field_17A);
            input.field_04 = 0;
            input.field_0C = state->field_24C;
            ship_crew_entries[i].field_0C = input.field_0C;
            input.field_10 = state->field_250;
            ship_crew_entries[i].field_08 = input.field_10;
            ship_crew_entries[i].field_04 = 0;
            ship_gauge_window_create(&input);
        }
    }
    ship_party_menu_reset();
    ship_route_entries_pending = 1;
    ship_hud_tasks_create();
}
