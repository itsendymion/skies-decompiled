typedef unsigned int u32;
typedef float f32;

typedef struct InterpTrackSetupRecord {
    u32 active;
    u32 value4;
    f32 value8;
    u32 valueC;
    u32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    unsigned char pad24[0x38];
} InterpTrackSetupRecord;

typedef struct InterpTrackSetupObject {
    unsigned char pad0[0x18];
    InterpTrackSetupRecord *records;
} InterpTrackSetupObject;

void interp_track_setup(InterpTrackSetupObject *object, int index, u32 value4, f32 value8,
                 u32 valueC, u32 value10, f32 value14, f32 value18,
                 f32 value1C, f32 value20) {
    InterpTrackSetupRecord *record = &object->records[index];

    record->active = 1;
    record->value4 = value4;
    record->value8 = value8;
    record->valueC = valueC;
    record->value14 = value14;
    record->value18 = value18;
    record->value1C = value1C;
    record->value20 = value20;
    record->value10 = value10;
}
