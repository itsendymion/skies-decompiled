typedef signed int s32;
typedef float f32;

extern f32 lbl_80349698;
extern f32 lbl_803496B8;

typedef struct {
    char pad[0x10];
    struct RouteGateStartCallbackNested *field_10;
} RouteGateStartCallbackParent;

typedef struct RouteGateStartCallbackNested {
    char pad[0x2c];
    s32 field_2c;
} RouteGateStartCallbackNested;

typedef struct {
    char pad[0x54];
    f32 field_54;
} RouteGateStartCallbackController;

typedef struct {
    char pad_00[0x48];
    s32 field_48;
    char pad_4c[0xc8];
    s32 field_114;
    char pad_118[0xb0];
    RouteGateStartCallbackController *field_1c8;
} RouteGateStartCallbackRecord;

extern s32 route_parameter_count_at_least(RouteGateStartCallbackRecord *arg0, s32 arg1);
extern s32 route_has_controller(RouteGateStartCallbackRecord *arg0);

/* Route gate "start" callback (housein1_gate_name slot 2): sets the yaw offset
   +0x114 from the kind-11 record's +0x2C (degrees) and the yaw +0x48 to
   offset plus the controller's base angle. */
void route_gate_start_callback(RouteGateStartCallbackRecord *arg0) {
    f32 value;

    if (arg0 != 0) {
        value = lbl_80349698;

        /* The record's first word must be at least 11. */
        if (route_parameter_count_at_least(arg0, 0xB) != 0) {
            value = (f32)((RouteGateStartCallbackParent *)arg0->field_1c8)->field_10->field_2c;
        }

        if (arg0 != 0) {
            /* 182.04445 = 65536/360: degrees to 16-bit angle units. */
            arg0->field_114 = (s32)(lbl_803496B8 * value);
            arg0->field_48 = arg0->field_114;

            if (route_has_controller(arg0) != 0) {
                arg0->field_48 += (s32)(lbl_803496B8 * arg0->field_1c8->field_54);
            }
        }
    }
}
