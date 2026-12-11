typedef signed short s16;
typedef signed int s32;

typedef struct {
    char pad_00[0x18];
    s32 value_18;
    s32 value_1C;
    s16 value_20;
    char pad_22[0x2];
    s16 value_24;
    char pad_26[0x6];
    s16 value_2C;
    s16 value_2E;
} ShipRecordResetFrameFieldsUnk;

/* Clears per-frame fields and counts down the +0x2E halfword. */
void ship_record_reset_frame_fields(ShipRecordResetFrameFieldsUnk *arg0) {
    arg0->value_20 = 0;
    arg0->value_18 = 0;
    arg0->value_1C = 0;
    arg0->value_24 = 0;
    arg0->value_2C = 0;

    if (arg0->value_2E != 0) {
        arg0->value_2E--;
    }
}
