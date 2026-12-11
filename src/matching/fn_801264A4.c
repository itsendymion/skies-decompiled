typedef struct ShipLaneTableSampleOutput {
    float x;
    float y;
    float z;
    int angle_x;
    int angle_y;
    int angle_z;
} ShipLaneTableSampleOutput;

extern void ship_lane_table_sample(ShipLaneTableSampleOutput *out, int index, float value);

void ship_path_sample_forward(ShipLaneTableSampleOutput *out, int index, float value) {
    ship_lane_table_sample(out, index, value);
}
