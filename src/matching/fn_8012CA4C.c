#pragma fp_contract on
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct ShipCommandWheelDrawData {
    u8 pad_00[0x14];
    u32 field_14;
} ShipCommandWheelDrawData;

typedef struct ShipCommandWheelDrawResource {
    u8 pad_00[4];
    ShipCommandWheelDrawData *data;
} ShipCommandWheelDrawResource;

typedef struct ShipCommandWheelDrawArg {
    void *list;
    f32 field_04;
    f32 field_08;
    u32 flags;
    u32 mode;
    f32 field_14;
    f32 field_18;
} ShipCommandWheelDrawArg;

typedef struct ShipCommandWheelDrawInner {
    u8 pad_00[2];
    u8 field_02;
    u8 field_03;
    u8 field_04;
    u8 field_05;
    u8 pad_06[2];
    f32 field_08;
    u8 pad_0C[4];
    f32 values_10[8];
    f32 values_30[8];
    s32 field_50;
    f32 values_54[2];
    s8 field_5c[2];
    s8 field_5e;
    u8 pad_5f[8];
    u8 field_67;
    s8 field_68;
} ShipCommandWheelDrawInner;

typedef struct ShipCommandWheelDrawRoot {
    u8 pad_00[0x24];
    ShipCommandWheelDrawInner *inner;
    ShipCommandWheelDrawResource **resources;
} ShipCommandWheelDrawRoot;

extern ShipCommandWheelDrawRoot *ship_command_wheel;
extern const f32 lbl_8034A430;
extern const f32 lbl_8034A434;
extern const f32 lbl_8034A438;
extern const f32 lbl_8034A440;
extern const f32 lbl_8034A444;
extern const f32 lbl_8034A448;

extern void ship_draw_sprite_group_context_f0(ShipCommandWheelDrawArg *arg);

void ship_command_wheel_draw(void) {
    ShipCommandWheelDrawArg arg;
    s32 i;

    for (i = 0; i < 0x12; i++) {
        if (i >= 0 && i < 8) {
            arg.list = ship_command_wheel->resources[i];
            arg.field_04 = lbl_8034A444 * (f32)i + lbl_8034A440;
            arg.field_08 = ship_command_wheel->inner->values_10[i];
            arg.flags = 0;
            arg.mode = 0;
            arg.field_14 = ship_command_wheel->inner->values_30[i];
            arg.field_18 = lbl_8034A430;
            if (i == 6 && (s32)ship_command_wheel->inner->field_03 != 1) {
                arg.field_18 = lbl_8034A434;
            }
            if (i == 7 && (s32)ship_command_wheel->inner->field_02 != 1) {
                arg.field_18 = lbl_8034A434;
            }
        }

        else if (i >= 8 && i < 0xc) {
            arg.list = ship_command_wheel->resources[i];
            arg.field_04 = lbl_8034A444 * (f32)i + lbl_8034A440;
            if (i == 8) {
                arg.field_08 = ship_command_wheel->inner->field_08;
            } else {
                arg.field_08 = lbl_8034A434;
            }
            arg.flags = 0;
            arg.mode = 0;
            arg.field_14 = lbl_8034A430;
            arg.field_18 = lbl_8034A430;
        }

        else if (i >= 0xc && i < 0xe) {
            ShipCommandWheelDrawInner *inner = ship_command_wheel->inner;
            s32 side;

            if ((s32)inner->field_05 == 1) {
                arg.list = ship_command_wheel->resources[i];
                arg.field_04 = lbl_8034A444 * (f32)i + lbl_8034A448;
                arg.field_08 = lbl_8034A430;
                arg.flags = 0;
                arg.mode = 0;
                side = i != 0xc;
                arg.field_18 = inner->values_54[side];
                if (((inner->field_5e &
                    (1 << inner->field_5c[side])) != 0) & 1U) {
                    arg.field_14 = lbl_8034A430;
                } else {
                    arg.field_14 = lbl_8034A438;
                }
                ship_draw_sprite_group_context_f0(&arg);
            }
        }

        else if (i >= 0xe && i < 0x10) {
            ShipCommandWheelDrawResource *resource;
            s8 state;

            arg.list = ship_command_wheel->resources[i];
            arg.field_04 = lbl_8034A444 * (f32)i + lbl_8034A448;
            arg.field_08 = lbl_8034A434;
            arg.flags = 0;
            arg.mode = 0;
            arg.field_18 = ship_command_wheel->inner->values_54[i != 0xe];
            arg.field_14 = lbl_8034A430;

            if ((s32)ship_command_wheel->inner->field_67 == 1) {
                state = ship_command_wheel->inner->field_68;
                if (state >= 0 && state < 3) {
                    u8 level = (3 - (u8)state) * 0x15 + 0xc0;
                    u8 red = level, green = level, blue = 0xC0, alpha = 0xFF;

                    resource = (ShipCommandWheelDrawResource *)arg.list;
                    resource->data->field_14 = ((u32)alpha << 24) + ((u32)red << 16) + ((u32)green << 8) + blue;
                } else {
                    resource = (ShipCommandWheelDrawResource *)arg.list;
                    resource->data->field_14 = 0xffc8c8c8;
                    ship_command_wheel->inner->field_68 = 4;
                    ship_command_wheel->inner->field_67 = 0;
                }
                ship_command_wheel->inner->field_68++;
            } else {
                ((ShipCommandWheelDrawResource *)arg.list)->data->field_14 = 0xffc8c8c8;
            }
        }

        else {
            arg.list = ship_command_wheel->resources[i];
            arg.field_04 = lbl_8034A444 * (f32)i + lbl_8034A448;
            arg.field_08 = lbl_8034A434;
            arg.flags = 0;
            arg.mode = 0;
            arg.field_14 = lbl_8034A430;
            arg.field_18 = lbl_8034A430;
        }

        if (i < 0xc || i >= 0xe) {
            ship_draw_sprite_group_context_f0(&arg);
        }
    }
}
