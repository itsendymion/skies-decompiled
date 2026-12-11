typedef unsigned int u32;
typedef float f32;

extern f32 lbl_80349698;

typedef struct {
    char pad[0x8];
    u32 field_8;
} GateCallbackInitNested;

typedef struct {
    char pad[0x1c];
    GateCallbackInitNested *field_1c;
} GateCallbackInitParent;

typedef struct {
    char pad[0xec];
    u32 field_ec;
    char pad_f0[0x9c];
    f32 field_18c;
    f32 field_190;
    char pad_194[0x4];
    u32 field_198;
    char pad_19c[0x2c];
    GateCallbackInitParent *field_1c8;
} GateCallbackInitRecord;

extern int controller_table_has_index(GateCallbackInitRecord *arg0, int arg1);

/* Route gate callback slot 0 "init": zeroes +0x18C/+0x190/+0x198 and
 * copies the controller +0x1C record's word +8 into +0xEC when present. */
void gate_callback_init(GateCallbackInitRecord *arg0) {
    f32 value;

    if (arg0 == 0) {
        return;
    }

    value = lbl_80349698;
    arg0->field_18c = value;
    arg0->field_190 = value;
    arg0->field_198 = 0;

    if (controller_table_has_index(arg0, 1) != 0) {
        arg0->field_ec = arg0->field_1c8->field_1c->field_8;
    }
}
