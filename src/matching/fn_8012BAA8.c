typedef signed short s16;
typedef signed char s8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipStatusGaugeDrawValuePayload {
    unsigned char pad_00[0x14];
    void *field_14;
} ShipStatusGaugeDrawValuePayload;

typedef struct ShipStatusGaugeDrawValueResource {
    unsigned char pad_00[4];
    ShipStatusGaugeDrawValuePayload *field_04;
    unsigned char pad_08[0x0c];
    f32 field_14;
    f32 field_18;
} ShipStatusGaugeDrawValueResource;

typedef struct ShipStatusGaugeDrawValueArg {
    s16 field_00;
    s16 field_02;
    s8 field_04;
    unsigned char pad_05[3];
    f32 field_08;
    f32 field_0c;
    void *field_10;
} ShipStatusGaugeDrawValueArg;

typedef struct ShipStatusGaugeDrawValueDrawArg {
    ShipStatusGaugeDrawValueResource *list;
    f32 field_04;
    f32 field_08;
    u32 flags;
    u32 mode;
    f32 field_14;
    f32 field_18;
} ShipStatusGaugeDrawValueDrawArg;

extern const f32 lbl_8034A3B8;
extern const f32 lbl_8034A3BC;

extern ShipStatusGaugeDrawValueResource *ship_gauge_digit_resource(s8 arg0);
extern void ship_draw_sprite_group_context_f0(ShipStatusGaugeDrawValueDrawArg *arg);

void ship_status_gauge_draw_value(ShipStatusGaugeDrawValueArg *arg) {
    ShipStatusGaugeDrawValueResource *resource;
    ShipStatusGaugeDrawValueDrawArg draw;
    s8 digit;

    digit = arg->field_04 / 10;
    if (digit > 0) {
        resource = ship_gauge_digit_resource(digit);
        draw.list = resource;
        resource->field_14 = arg->field_00;
        draw.list->field_18 = arg->field_02;
        draw.list->field_04->field_14 = arg->field_10;
        draw.field_04 = arg->field_08;
        draw.field_08 = lbl_8034A3B8;
        draw.flags = 0;
        draw.mode = 0;
        draw.field_14 = lbl_8034A3BC;
        draw.field_18 = arg->field_0c;
        ship_draw_sprite_group_context_f0(&draw);
    }

    digit = arg->field_04 % 10;
    resource = ship_gauge_digit_resource(digit);
    draw.list = resource;
    resource->field_14 = arg->field_00 + 16;
    draw.list->field_18 = arg->field_02;
    draw.list->field_04->field_14 = arg->field_10;
    draw.field_04 = arg->field_08;
    draw.field_08 = lbl_8034A3B8;
    draw.flags = 0;
    draw.mode = 0;
    draw.field_14 = lbl_8034A3BC;
    draw.field_18 = arg->field_0c;
    ship_draw_sprite_group_context_f0(&draw);
}
