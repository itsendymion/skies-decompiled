typedef unsigned int u32;
typedef float f32;

extern f32 lbl_80349698;
extern f32 lbl_803496AC;

typedef struct {
    char pad[0x4];
    u32 field_4;
} InnerRecord;

typedef struct {
    char pad[0xe8];
    InnerRecord *field_e8;
    char pad_ec[0xa0];
    f32 field_18c;
    f32 field_190;
    char pad_194[0x4];
    u32 field_198;
} GateCallbackStartRecord;

/* Route gate callback slot 2 "start": +0x18C = (f32)(+0xE8)->+4 - 1 or 0,
 * +0x190 = 0, sets the completion word. */
void gate_callback_start(GateCallbackStartRecord *arg0) {
    f32 value;
    InnerRecord *inner;

    if (arg0 == 0) {
        return;
    }

    inner = arg0->field_e8;
    if (inner != 0) {
        value = (f32)inner->field_4 - lbl_803496AC;
    } else {
        value = lbl_80349698;
    }

    arg0->field_18c = value;
    arg0->field_190 = lbl_80349698;
    arg0->field_198 = 1;
}
