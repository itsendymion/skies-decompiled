typedef signed short s16;
typedef signed int s32;

typedef struct ShipCameraTableEntryConfigureRecord {
    s16 field_00;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    s16 field_08;
    s16 field_0A;
    s16 field_0C;
    s16 field_0E;
    s16 field_10;
    s16 field_12;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1A;
    s16 field_1C;
    s16 field_1E;
    s16 field_20;
    s16 field_22;
    s16 field_24;
    s16 field_26;
    s16 field_28;
    s16 field_2A;
    s16 field_2C;
    s16 field_2E;
    s16 field_30;
} ShipCameraTableEntryConfigureRecord;

typedef struct ShipCameraTableEntryConfigureInput {
    s32 index_0;
    s32 index_1;
    s32 index_2;
    s32 index_3;
    s32 value_0;
    s32 value_1;
    s32 value_2;
    s32 value_3;
    s32 value_4;
    s32 value_5;
    s32 value_6;
    s32 value_7;
    s32 value_8;
    s32 value_9;
    s32 value_10;
    s32 value_11;
    s32 value_12;
    s32 value_13;
    s32 value_14;
    s32 value_15;
    s32 value_16;
    s32 value_17;
    s32 value_18;
    s32 value_19;
    s32 value_20;
} ShipCameraTableEntryConfigureInput;

void ship_camera_table_entry_configure(ShipCameraTableEntryConfigureRecord *base, ShipCameraTableEntryConfigureInput *input)
{
    ShipCameraTableEntryConfigureRecord *record = (ShipCameraTableEntryConfigureRecord *)((char *)base
        + input->index_0 * 0xC80
        + input->index_1 * 0x320
        + input->index_2 * 0x190
        + input->index_3 * 0x32);

    record->field_00 = input->value_0;
    record->field_02 = input->value_1;
    record->field_04 = input->value_1;
    record->field_06 = input->value_2;
    record->field_08 = input->value_3;
    record->field_2A = input->value_4;
    record->field_2C = input->value_5;
    record->field_0A = input->value_6;
    record->field_0C = input->value_7;
    record->field_0E = input->value_8;
    record->field_10 = input->value_9;
    record->field_12 = input->value_10;
    record->field_14 = input->value_10;
    record->field_16 = input->value_11;
    record->field_18 = input->value_11;
    record->field_1A = input->value_12;
    record->field_1C = input->value_13;
    record->field_2E = input->value_14;
    record->field_30 = input->value_15;
    record->field_1E = input->value_16;
    record->field_20 = input->value_17;
    record->field_22 = input->value_18;
    record->field_24 = input->value_19;
    record->field_26 = input->value_20;
    record->field_28 = input->value_20;
}
