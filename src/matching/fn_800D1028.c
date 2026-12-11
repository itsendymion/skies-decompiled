typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldShipMotionInitData {
    u16 field_00;
    char pad_02[0x6];
    f32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 field_14;
} FieldShipMotionInitData;

typedef struct FieldShipMotionInitObj {
    char pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    char pad_044[0x4];
    u32 field_048;
    char pad_04C[0x14];
    f32 field_060;
    char pad_064[0x8];
    u32 field_06C;
    char pad_070[0x48];
    f32 field_0B8;
    char pad_0BC[0x4];
    u32 field_0C0;
    char pad_0C4[0x40];
    f32 field_104;
    f32 field_108;
    f32 field_10C;
    char pad_110[0x54];
    f32 field_164;
    char pad_168[0x4];
    u16 field_16C;
    char pad_16E[0xEE];
    FieldShipMotionInitData *field_25C;
} FieldShipMotionInitObj;

static const f32 lbl_803492F8 = 0.3f;
static const f32 lbl_803492FC = 1.0f;
static const f32 lbl_80349310 = 0.0f;
static const f32 lbl_80349350 = 4.0f;

extern u32 angle_ease_toward(s32 arg0, f32 arg1, u32 arg2);
extern void actor_entry_table_update(FieldShipMotionInitObj *obj);
extern void actor_entry_table_draw(FieldShipMotionInitObj *obj);
extern f32 angle_sine_16bit(s32 angle);

int field_ship_motion_init(FieldShipMotionInitObj *obj) {
    u32 saved_048;
    u32 angle;
    FieldShipMotionInitData *data;
    f32 zero;
    f32 value;

    data = obj->field_25C;
    zero = lbl_80349310;
    data->field_00 = 0;
    value = lbl_80349350;
    data->field_14 = zero;
    data->field_10 = zero;
    data->field_0C = zero;
    obj->field_06C = angle_ease_toward(0, value, obj->field_06C);

    zero = lbl_80349310;
    obj->field_104 = obj->field_038;
    obj->field_108 = obj->field_03C;
    obj->field_10C = obj->field_040;
    obj->field_164 = zero;
    obj->field_060 = zero;

    saved_048 = obj->field_048;
    obj->field_048 = saved_048 + obj->field_06C;
    obj->field_16C = 1;
    actor_entry_table_update(obj);

    {
        f32 factor;
        f32 base;
        f32 abs_value;
        f32 denom;

        angle = obj->field_0C0;
        base = lbl_803492FC;
        obj->field_0C0 = 0;
        abs_value = __fabs(obj->field_164);
        denom = data->field_08;
        abs_value /= denom;
        factor = base - abs_value;
        factor *= lbl_803492F8;
        obj->field_0B8 = factor * angle_sine_16bit((s32)angle);
    }

    if (lbl_80349310 < obj->field_164) {
        if ((angle & 0x7FFFF) != 0) {
            angle = (angle + 0x100) & 0xFFFF;
        }
    } else {
        angle = (angle + 0x100) & 0xFFFF;
    }

    actor_entry_table_draw(obj);
    obj->field_16C = 0;
    obj->field_0C0 = angle;
    obj->field_048 = saved_048;
    return 1;
}
