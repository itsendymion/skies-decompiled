#pragma fp_contract on

typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

typedef struct Fn8012D760Vector {
    f32 x;
    f32 y;
    f32 z;
} Fn8012D760Vector;

typedef f32 Fn8012D760Matrix[4][4];

typedef struct Fn8012D760Record {
    u8 pad_00[0x14];
    f32 x;
    f32 y;
} Fn8012D760Record;

typedef struct Fn8012D760Inner {
    u8 pad_00[0x08];
    f32 base;
    f32 angle;
    f32 quantized[8];
} Fn8012D760Inner;

typedef struct Fn8012D760Root {
    u8 pad_00[0x24];
    Fn8012D760Inner *inner;
    Fn8012D760Record **records;
} Fn8012D760Root;

extern Fn8012D760Root *ship_command_wheel;
extern const f32 lbl_8034A430;
extern const f32 lbl_8034A434;
extern const f32 lbl_8034A450;
extern const f32 lbl_8034A458;
extern const f32 lbl_8034A45C;
extern const f32 lbl_8034A460;
extern const f32 lbl_8034A464;
extern const f32 lbl_8034A468;
extern const f32 lbl_8034A46C;
extern const f32 lbl_8034A470;
extern const f32 lbl_8034A474;
extern const f32 lbl_8034A478;
extern const f32 lbl_8034A47C;
extern const f32 lbl_8034A480;
extern const f32 lbl_8034A484;
extern const f32 lbl_8034A488;
extern const f32 lbl_8034A48C;
extern const f32 lbl_8034A490;
extern const f32 lbl_8034A494;

extern void render_matrix_set_identity(Fn8012D760Matrix matrix);
extern void render_matrix_rotate_about_axis(Fn8012D760Matrix matrix,
                        Fn8012D760Vector *axis, int angle);
extern void render_matrix_transform_point(Fn8012D760Matrix matrix,
                        Fn8012D760Vector *input,
                        Fn8012D760Vector *output);

void ship_command_wheel_rotate(s8 arg0) {
    Fn8012D760Vector input;
    Fn8012D760Vector output;
    Fn8012D760Vector axis;
    Fn8012D760Matrix matrix;
    unsigned int angle;
    int i;
    f32 delta;
    Fn8012D760Inner *inner;
    f32 zero;
    f32 one;
    f32 pivot_y;
    f32 offset_x;
    f32 pivot_x;
    f32 value;

    delta = lbl_8034A458 * (f32)arg0 / lbl_8034A45C;
    ship_command_wheel->inner->angle += delta;
    angle = (int)(lbl_8034A460 * delta);
    zero = lbl_8034A434;
    one = lbl_8034A430;
    pivot_x = lbl_8034A464;
    offset_x = lbl_8034A468;
    pivot_y = lbl_8034A46C;
    axis.x = zero;
    axis.y = zero;
    axis.z = one;

    for (i = 0; i < 8; i++) {
        Fn8012D760Record *record = ship_command_wheel->records[i];

        input.x = pivot_x + record->x - offset_x;
        input.y = pivot_x + record->y - pivot_y;
        input.z = zero;
        render_matrix_set_identity(matrix);
        render_matrix_rotate_about_axis(matrix, &axis, angle);
        render_matrix_transform_point(matrix, &input, &output);
        record->x = offset_x + (output.x - pivot_x);
        record->y = pivot_y + (output.y - pivot_x);
    }

    inner = ship_command_wheel->inner;
    value = (f32)(int)((lbl_8034A470 * inner->angle + lbl_8034A474) * lbl_8034A460);
    inner->quantized[0] = value;
    inner = ship_command_wheel->inner;
    value = (f32)(int)((lbl_8034A470 * inner->angle + lbl_8034A478) * lbl_8034A460);
    inner->quantized[1] = value;
    inner = ship_command_wheel->inner;
    value = (f32)(int)((lbl_8034A470 * inner->angle + lbl_8034A47C) * lbl_8034A460);
    inner->quantized[2] = value;
    inner = ship_command_wheel->inner;
    value = (f32)(int)((lbl_8034A470 * inner->angle + lbl_8034A480) * lbl_8034A460);
    inner->quantized[3] = value;
    inner = ship_command_wheel->inner;
    value = (f32)(int)((lbl_8034A470 * inner->angle + lbl_8034A484) * lbl_8034A460);
    inner->quantized[4] = value;
    inner = ship_command_wheel->inner;
    value = (f32)(int)((lbl_8034A470 * inner->angle + lbl_8034A488) * lbl_8034A460);
    inner->quantized[5] = value;
    inner = ship_command_wheel->inner;
    value = (f32)(int)((lbl_8034A470 * inner->angle + lbl_8034A48C) * lbl_8034A460);
    inner->quantized[6] = value;
    inner = ship_command_wheel->inner;
    value = (f32)(int)((lbl_8034A470 * inner->angle + lbl_8034A490) * lbl_8034A460);
    inner->quantized[7] = value;
    inner = ship_command_wheel->inner;
    value = (f32)(int)(lbl_8034A460 * (lbl_8034A494 * (inner->angle / lbl_8034A45C)));
    inner->base = value;
}
