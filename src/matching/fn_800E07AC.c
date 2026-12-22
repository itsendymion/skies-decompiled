typedef signed int s32;
typedef float f32;

extern f32 lbl_80349698;
extern f32 lbl_803496B8;

typedef struct {
    char pad[0x54];
    f32 field_54;
} RouteGateLeaveCallbackController;

typedef struct {
    char pad_00[0x48];
    s32 field_48;
    char pad_4c[0xc8];
    s32 field_114;
    char pad_118[0x4c];
    f32 field_164;
    char pad_168[0x60];
    RouteGateLeaveCallbackController *field_1c8;
    char pad_1cc[0x88];
    f32 field_254;
} RouteGateLeaveCallbackRecord;

extern s32 route_has_controller(RouteGateLeaveCallbackRecord *arg0);

/* Route gate "leave" callback (housein1_gate_name slot 4): clears the yaw offset,
   resets the yaw +0x48 to the controller's base angle and zeroes the rate
   +0x164 and target +0x254. */
void route_gate_leave_callback(RouteGateLeaveCallbackRecord *arg0) {
    f32 value;

    if (arg0 != 0) {
        if (arg0 != 0) {
            arg0->field_114 = 0;
            arg0->field_48 = arg0->field_114;

            if (route_has_controller(arg0) != 0) {
                /* 182.04445 = 65536/360: degrees to 16-bit angle units. */
                value = lbl_803496B8 * arg0->field_1c8->field_54;
                arg0->field_48 += (s32)value;
            }
        }

        value = lbl_80349698;
        arg0->field_164 = value;
        arg0->field_254 = value;
    }
}
