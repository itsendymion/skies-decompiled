typedef unsigned int u32;

typedef struct DrawContextFillDefaultsRecord {
    u32 flags_00;
    int identifier_04;
    u32 value_08;
    float values_0C[4];
    u32 value_1C;
    u32 value_20;
    u32 value_24;
} DrawContextFillDefaultsRecord;

extern const float lbl_8034BCD8;

void draw_context_fill_defaults(int mode, DrawContextFillDefaultsRecord *record) {
    record->flags_00 = 0x328;
    if (mode == 0) {
        record->flags_00 |= 0x4;
    } else if (mode == 1) {
        record->flags_00 |= 0x800;
    }

    record->identifier_04 = -1;
    record->value_08 = 0;
    record->values_0C[0] = lbl_8034BCD8;
    record->values_0C[1] = lbl_8034BCD8;
    record->values_0C[2] = lbl_8034BCD8;
    record->values_0C[3] = lbl_8034BCD8;
    record->value_1C = 8;
    record->value_20 = 6;
    record->value_24 = 0;
}
