typedef struct Fn80157684Output {
    float x;
    float y;
    float z;
    int angle_x;
    int angle_y;
    int angle_z;
} Fn80157684Output;

extern void ship_lane_table_sample(Fn80157684Output *out, int index, float value);

void ship_path_sample_forward(Fn80157684Output *out, int index, float value) {
    ship_lane_table_sample(out, index, value);
}
