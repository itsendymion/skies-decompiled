typedef unsigned char u8;
typedef signed char s8;
typedef float f32;

typedef struct ShipStatusGaugeStateStepInner {
    u8 field_00;
    s8 field_01;
    u8 pad_02[2];
    f32 field_04;
    f32 field_08;
    int field_0c;
} ShipStatusGaugeStateStepInner;

typedef struct ShipStatusGaugeStateStepPayload {
    u8 pad_00[0x14];
    f32 field_14;
    f32 field_18;
} ShipStatusGaugeStateStepPayload;

typedef struct ShipStatusGaugeStateStepResource {
    ShipStatusGaugeStateStepPayload *field_00;
} ShipStatusGaugeStateStepResource;

typedef struct ShipStatusGaugeStateStepRoot {
    u8 pad_00[0x24];
    ShipStatusGaugeStateStepInner *field_24;
    ShipStatusGaugeStateStepResource *field_28;
} ShipStatusGaugeStateStepRoot;

extern ShipStatusGaugeStateStepRoot *ship_status_gauge;
extern const f32 lbl_8034A3B8;
extern const f32 lbl_8034A3C0;
extern const f32 lbl_8034A3C4;

extern void ship_compass_dial_step(s8 arg0);
extern void ship_status_gauge_draw(void);
extern void ship_status_gauge_animate_bar(void);

int ship_status_gauge_state_step(void) {
    ShipStatusGaugeStateStepInner *inner = ship_status_gauge->field_24;

    switch ((s8)inner->field_01) {
    case 0:
        inner->field_0c = 0;
        break;
    case 1:
        ship_status_gauge->field_28->field_00->field_14 = lbl_8034A3C0;
        ship_status_gauge->field_28->field_00->field_18 = lbl_8034A3C4;
        ship_status_gauge->field_24->field_04 = lbl_8034A3B8;
        ship_status_gauge->field_24->field_08 = lbl_8034A3B8;
        if (ship_status_gauge != 0) {
            ship_status_gauge->field_24->field_01 = 0;
        }
        ship_status_gauge->field_24->field_0c = 0;
        break;
    case 2:
        inner->field_0c += 1;
        ship_compass_dial_step(-1);
        inner = ship_status_gauge->field_24;
        if (inner->field_0c >= 3) {
            if (ship_status_gauge != 0) {
                ship_status_gauge->field_24->field_01 = 0;
            }
            ship_status_gauge->field_24->field_0c = 0;
        }
        break;
    default:
        break;
    }

    ship_status_gauge_animate_bar();
    if ((s8)ship_status_gauge->field_24->field_00 == 0) {
        ship_status_gauge_draw();
    }
    return 1;
}
