typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

typedef struct ShipCommandWheelResourceStepInner {
    s8 field_00;
    s8 field_01;
    u8 field_02;
    u8 field_03;
    u8 field_04;
    u8 field_05;
    u8 field_06;
    u8 pad_07[0x49];
    int field_50;
    f32 field_54;
    f32 field_58;
    u8 field_5c;
    u8 field_5d;
} ShipCommandWheelResourceStepInner;

typedef struct ShipCommandWheelResourceStepRoot {
    u8 pad_00[0x24];
    ShipCommandWheelResourceStepInner *inner;
    void **resources;
} ShipCommandWheelResourceStepRoot;

extern ShipCommandWheelResourceStepRoot *ship_command_wheel;
#define ROOT ship_command_wheel
extern const f32 lbl_8034A430;
extern const f32 lbl_8034A434;
extern const f32 lbl_8034A43C;

extern void ship_command_wheel_select_pair(int);
extern void ship_command_wheel_rotate(int);
extern void ship_command_wheel_init_resources(void);
extern void ship_command_wheel_highlight_step(void);
extern void ship_command_wheel_replace_resources(void);
extern void ship_command_wheel_draw(void);

int ship_command_wheel_resource_step(void *unused) {
    s8 state = ROOT->inner->field_01;
    ShipCommandWheelResourceStepInner *inner = ROOT->inner;

    (void)unused;
    switch (state) {
    case 0:
        inner->field_50 = 0;
        break;
    case 3:
        ship_command_wheel_select_pair(inner->field_06);
        if (ship_command_wheel != 0) {
            ROOT->inner->field_01 = 4;
        }
        /* fall through */
    case 4:
        inner = ROOT->inner;
        inner->field_50++;
        ship_command_wheel_rotate(ROOT->inner->field_06);
        inner = ROOT->inner;
        inner->field_54 -= lbl_8034A43C;
        inner = ROOT->inner;
        inner->field_58 += lbl_8034A43C;
        if (ROOT->inner->field_50 >= 3) {
            ROOT->resources[0x30 / 4] = ROOT->resources[0x34 / 4];
            ROOT->resources[0x38 / 4] = ROOT->resources[0x3c / 4];
            inner = ROOT->inner;
            inner->field_54 = lbl_8034A430;
            inner = ROOT->inner;
            inner->field_58 = lbl_8034A434;
            inner = ROOT->inner;
            inner->field_5c = inner->field_5d;
            if (ship_command_wheel != 0) {
                ROOT->inner->field_01 = 0;
            }
            ROOT->inner->field_50 = 0;
        }
        break;
    case 5:
        if (ship_command_wheel != 0) {
            inner->field_01 = 6;
        }
        break;
    case 6:
        ship_command_wheel_init_resources();
        inner = ROOT->inner;
        inner->field_50++;
        if (ROOT->inner->field_50 >= 3) {
            if (ship_command_wheel != 0) {
                ROOT->inner->field_01 = 0;
            }
            ROOT->inner->field_50 = 0;
        }
        break;
    case 7:
        if (ship_command_wheel != 0) {
            inner->field_01 = 8;
        }
        break;
    case 8:
        ship_command_wheel_highlight_step();
        inner = ROOT->inner;
        inner->field_50++;
        if (ROOT->inner->field_50 >= 3) {
            if (ship_command_wheel != 0) {
                ROOT->inner->field_01 = 0;
            }
            ROOT->inner->field_50 = 0;
        }
        break;
    case 9:
        ship_command_wheel_replace_resources();
        if (ship_command_wheel != 0) {
            ROOT->inner->field_01 = 0;
        }
        ROOT->inner->field_50 = 0;
        break;
    }

    if (ROOT->inner->field_00 == 0) {
        ship_command_wheel_draw();
    }
    return 1;
}
