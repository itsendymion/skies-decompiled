typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct FloatRecord {
    u16 field_00;
    u8 pad_02[2];
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    s32 field_10;
    s32 field_14;
    f32 field_18;
    f32 field_1c;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2c;
    s32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3c;
    f32 field_40;
    f32 field_44;
    f32 field_48;
} FloatRecord;

extern const f32 lbl_8034BE10;
extern const f32 lbl_8034BE14;
extern const f32 lbl_8034BE18;

void plain_sprite_set_placement(
    FloatRecord* record,
    f32 value_08,
    f32 value_34,
    f32 value_38,
    f32 value_3c,
    f32 value_40,
    f32 value_44,
    f32 value_48
) {
    record->field_00 = 1;
    record->field_04 = lbl_8034BE14;
    record->field_08 = value_08;
    record->field_0c = lbl_8034BE10;
    record->field_10 = 0;
    record->field_14 = 0;
    record->field_18 = lbl_8034BE18;
    record->field_1c = lbl_8034BE18;
    record->field_20 = 1;
    record->field_24 = -1;
    record->field_28 = -1;
    record->field_2c = -1;
    record->field_30 = -1;
    record->field_34 = value_34;
    record->field_38 = value_38;
    record->field_3c = value_3c;
    record->field_40 = value_40;
    record->field_44 = value_44;
    record->field_48 = value_48;
}
