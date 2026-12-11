typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;

typedef struct ShipDisplayControlRunEmitterOutput {
    int field_00;
    int field_04;
    s16 flags_08;
    s16 field_0a;
    s16 field_0c;
    s16 field_0e;
    int field_10;
} ShipDisplayControlRunEmitterOutput;

typedef struct ShipDisplayControlRunEmitterRecord {
    int field_00;
    int field_04;
    char pad_08[4];
    int field_0c;
    int field_10;
} ShipDisplayControlRunEmitterRecord;

typedef struct ShipDisplayControlRunEmitterNested {
    char pad_000[0x1ef];
    s8 field_1ef;
    char pad_1f0[0x40];
    u16 field_230;
} ShipDisplayControlRunEmitterNested;

typedef struct ShipDisplayControlRunEmitterOwner {
    char pad_00[0x24];
    ShipDisplayControlRunEmitterNested *nested;
} ShipDisplayControlRunEmitterOwner;

typedef struct ShipDisplayControlRunEmitterState {
    int active;
    s16 field_04;
    s16 field_06;
    int index;
    char *records;
    ShipDisplayControlRunEmitterOutput *output;
    char pad_14[0x28];
    int field_3c;
    int field_40;
    ShipDisplayControlRunEmitterOwner *owner;
} ShipDisplayControlRunEmitterState;

void ship_display_control_run_emitter(ShipDisplayControlRunEmitterState *state) {
    ShipDisplayControlRunEmitterOutput *output = state->output;
    ShipDisplayControlRunEmitterRecord *record;

    state->field_04 = 0;
    if (state->active == 0) {
        return;
    }

    record = (ShipDisplayControlRunEmitterRecord *)(state->records + state->index * 0x1c + 0x14);
    if (record->field_10 == 0) {
        return;
    }
    if (state->owner->nested->field_1ef == 0) {
        return;
    }
    if (state->field_06 != 0) {
        return;
    }

    state->field_06 = 1;
    state->field_04 = 1;

    if (record->field_04 == -1) {
        output->flags_08 |= 1;
        if (record->field_0c >= 0 && record->field_0c <= 6) {
            int value = record->field_0c;

            if (output->field_00 > value) {
                value = output->field_00;
            }
            output->field_00 = value;
            if (state->owner->nested->field_230 != 0) {
                output->field_04 = state->field_40;
            } else {
                output->field_04 = state->field_3c;
            }
        }
        output->field_0a = 1;
        return;
    }

    output->flags_08 |= 1;
    if (output->field_0e == 0) {
        output->field_0c = 1;
        output->field_10 = record->field_04;
    }
    output->field_0e = 1;
}
