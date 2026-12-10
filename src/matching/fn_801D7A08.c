typedef unsigned char u8;
typedef float f32;

typedef struct BootstrapUpperFloatRecord {
    u8 pad_00[0x34];
    f32 field_34;
    f32 field_38;
    f32 field_3c;
    f32 field_40;
    f32 field_44;
    f32 field_48;
} BootstrapUpperFloatRecord;

void plain_sprite_set_offset(BootstrapUpperFloatRecord* record, f32 field_44, f32 field_48) {
    record->field_44 = field_44;
    record->field_48 = field_48;
}

void plain_sprite_set_rectangle(
    BootstrapUpperFloatRecord* record,
    f32 field_34,
    f32 field_38,
    f32 field_3c,
    f32 field_40
) {
    record->field_34 = field_34;
    record->field_38 = field_38;
    record->field_3c = field_3c;
    record->field_40 = field_40;
}
