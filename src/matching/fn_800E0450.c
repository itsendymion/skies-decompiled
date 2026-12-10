typedef unsigned int u32;
typedef float f32;

extern f32 lbl_80349698;

typedef struct {
    char pad[0x18c];
    f32 field_18c;
    f32 field_190;
    char pad_194[0x4];
    u32 field_198;
} FloatResetRecord;

/* Route gate callback slot 4 "leave": zeroes +0x18C/+0x190 and sets the
 * completion word. */
void route_gate_leave_slot4(FloatResetRecord *arg0) {
    f32 value;
    if (arg0 == 0) {
        return;
    }
    value = lbl_80349698;
    arg0->field_18c = value;
    arg0->field_190 = value;
    arg0->field_198 = 1;
}
