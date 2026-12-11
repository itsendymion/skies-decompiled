typedef signed int s32;
typedef float f32;

typedef struct ShipLaneTableSampleOutput {
    f32 x;
    f32 y;
    f32 z;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
} ShipLaneTableSampleOutput;

typedef struct ShipLaneTableSampleEntry {
    f32 x;
    f32 y;
    f32 z;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
} ShipLaneTableSampleEntry;

extern s32 ship_round_phase;
extern s32 ship_round_start_clock;
extern void *ship_lane_table;
extern f32 ship_battle_clock;
extern const f32 lbl_8034A8F8;
extern const f32 lbl_8034A920;

void ship_lane_table_sample(ShipLaneTableSampleOutput *out, s32 index, f32 value) {
    f32 sample = value + (lbl_8034A920 + (ship_battle_clock - (f32)ship_round_start_clock));
    s32 sample_index;
    ShipLaneTableSampleEntry *entry;

    if (ship_lane_table != 0 && *(s32 *)((char *)ship_lane_table + 0x42348) != 0) {
        sample_index = (s32)sample;
        entry = (ShipLaneTableSampleEntry *)((char *)ship_lane_table +
                                    index * 0x211A4 +
                                    ship_round_phase * 0x8468 +
                                    sample_index * 0x18);
        out->x = entry->x;
        out->y = entry->y;
        out->z = entry->z;
        out->angle_x = (s32)(f32)entry->angle_x;
        out->angle_y = (s32)(f32)entry->angle_y;
        out->angle_z = (s32)(f32)entry->angle_z;
    } else {
        out->x = lbl_8034A8F8;
        out->y = lbl_8034A8F8;
        out->z = lbl_8034A8F8;
        out->angle_x = 0;
        out->angle_y = 0;
        out->angle_z = 0;
    }
}
