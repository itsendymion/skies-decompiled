typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct ShipSelectorEventProbeAndToggleTable {
    s32 count_00;
    u32 entries_04[1];
} ShipSelectorEventProbeAndToggleTable;

typedef struct ShipSelectorEventProbeAndToggleContainer {
    u8 pad_00[0x1C];
    ShipSelectorEventProbeAndToggleTable *table_1C;
} ShipSelectorEventProbeAndToggleContainer;


typedef struct ShipSelectorEventProbeAndToggleState {
    u8 pad_000[0x38];
    Vec3f position_38;
    u8 pad_044[0xA4];
    u32 current_E8;
    u8 pad_0EC[4];
    u32 previous_F0;
    u8 pad_0F4[0x98];
    f32 time_18C;
    u8 pad_190[8];
    s32 field_198;
    s32 field_19C;
    f32 previous_time_1A0;
    f32 start_time_1A4;
    u8 pad_1A8[0x20];
    ShipSelectorEventProbeAndToggleContainer *container_1C8;
} ShipSelectorEventProbeAndToggleState;

typedef struct ShipSelectorEventProbeAndToggleEvent {
    u8 pad_00[4];
    s8 kind_04;
    s8 enabled_05;
    s8 shown_06;
    s8 mode_07;
    u8 pad_08[0x0F];
    s8 flag_17;
    u8 pad_18[2];
    s16 pending_1A;
    u8 pad_1C[0x18];
    s16 done_34;
    u8 pad_36[0x1E];
    Vec3f target_54;
} ShipSelectorEventProbeAndToggleEvent;

typedef struct ShipSelectorEventProbeAndToggleGlobal {
    u8 pad_00[0xC0];
    s8 flag_C0;
} ShipSelectorEventProbeAndToggleGlobal;

extern ShipSelectorEventProbeAndToggleGlobal script_byte_variables;
extern const f32 lbl_8034A19C;

extern u32 route_chain_list_word(ShipSelectorEventProbeAndToggleState *state, s32 index);
extern void ship_object_copy_transform_state(ShipSelectorEventProbeAndToggleState *state, ShipSelectorEventProbeAndToggleEvent *event);
typedef struct ShipSelectorEventProbeAndToggleBasis {
    Vec3f position;
    s32 angles[3];
    u8 pad_18[0x0C];
} ShipSelectorEventProbeAndToggleBasis;

typedef struct ShipSelectorEventProbeAndToggleProbe {
    Vec3f saved;
    ShipSelectorEventProbeAndToggleBasis basis;
} ShipSelectorEventProbeAndToggleProbe;

extern void ship_lane_table_sample(ShipSelectorEventProbeAndToggleBasis *out, s32 mode, f32 value);
extern void script_request_queue(u16 identifier);
extern void ship_gate_draw_probe_pose(ShipSelectorEventProbeAndToggleState *state, ShipSelectorEventProbeAndToggleEvent *event, s32 value);

/* The state record never overlaps the stack probe: the __restrict contract lets the compiler
 * read the position before the probe stores and hoist the restore loads (retail shape). */
void ship_selector_event_probe_and_toggle(ShipSelectorEventProbeAndToggleState *__restrict state, ShipSelectorEventProbeAndToggleEvent *event) {
    ShipSelectorEventProbeAndToggleProbe probe;
    f32 x;
    f32 y;
    f32 z;
    s32 value;
    u32 result;
    s8 index;
    ShipSelectorEventProbeAndToggleContainer *container;
    ShipSelectorEventProbeAndToggleTable *table;

    switch (event->kind_04) {
    case 0x18:
        x = state->position_38.x;
        y = state->position_38.y;
        z = state->position_38.z;
        probe.saved.z = z;
        probe.saved.y = y;
        probe.saved.x = x;
        ship_lane_table_sample(&probe.basis, 1, lbl_8034A19C);
        if (probe.basis.position.x != event->target_54.x || probe.basis.position.y != event->target_54.y || probe.basis.position.z != event->target_54.z) {
            if (event->done_34 == 0) {
                script_request_queue(0x74CC);
            }
            value = 0;
        } else {
            value = 2;
        }
        ship_gate_draw_probe_pose(state, event, value);
        state->position_38.z = probe.saved.z;
        state->position_38.y = probe.saved.y;
        state->position_38.x = probe.saved.x;
        break;
    case 0x1D:
        if (script_byte_variables.flag_C0 == 1) {
            if (event->enabled_05 == 0) {
                event->enabled_05 = 1;
                event->shown_06 = -1;
                event->flag_17 = 1;
                event->pending_1A = 0;
            }
        } else if (event->enabled_05 == 1) {
            event->enabled_05 = 0;
            event->shown_06 = -1;
            event->flag_17 = 0;
            event->pending_1A = 0;
        }
        if (event->pending_1A == 0 && event->enabled_05 != event->shown_06) {
            event->pending_1A = 1;
            if (event->enabled_05 == -1) {
                event->enabled_05 = 0;
            }
            event->shown_06 = event->enabled_05;
            index = event->enabled_05;
            container = state->container_1C8;
            if (event->mode_07 != 0) {
                result = route_chain_list_word(state, index);
                state->field_198 = 0;
                state->previous_F0 = state->current_E8;
                state->current_E8 = result;
                state->field_19C = 0;
                state->previous_time_1A0 = state->time_18C;
                state->time_18C = lbl_8034A19C;
                state->start_time_1A4 = lbl_8034A19C;
            } else {
                state->time_18C = lbl_8034A19C;
                table = container->table_1C;
                state->current_E8 = (table->count_00 > index) ? table->entries_04[index] : 0;
            }
            ship_object_copy_transform_state(state, event);
        }
        break;
    }
    event->done_34 = 1;
}
