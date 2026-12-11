typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FadeWipeResetQuadViewport {
    u8 pad_00[0x28];
    f32 field_28;
    f32 field_2C;
} FadeWipeResetQuadViewport;

typedef struct FadeWipeResetQuadRecord {
    u8 pad_00[0x20];
    f32 field_20;
    u8 pad_24[0x14];
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    f32 field_48;
    u32 field_4C;
    f32 field_50;
    f32 field_54;
    f32 field_58;
    f32 field_5C;
    f32 field_60;
    u32 field_64;
    f32 field_68;
    f32 field_6C;
    f32 field_70;
    f32 field_74;
    f32 field_78;
    u32 field_7C;
    f32 field_80;
    f32 field_84;
    f32 field_88;
    f32 field_8C;
    f32 field_90;
    u32 field_94;
} FadeWipeResetQuadRecord;

extern const f32 text_draw_depth;
extern FadeWipeResetQuadViewport projection_state;
extern const f32 lbl_80349F38;
extern const f32 lbl_80349F50;
extern const f32 lbl_80349F54;

void fade_wipe_reset_quad(FadeWipeResetQuadRecord *record) {
    f32 scale_x = projection_state.field_28;
    f32 value_x = scale_x * lbl_80349F50;
    f32 value_y = projection_state.field_2C * lbl_80349F54;

    record->field_20 = text_draw_depth + record->field_20;
    record->field_38 = lbl_80349F38;
    record->field_3C = lbl_80349F38;
    record->field_40 = record->field_20;
    record->field_44 = lbl_80349F38;
    record->field_48 = lbl_80349F38;
    record->field_4C = (u32)-1;
    record->field_50 = lbl_80349F38;
    record->field_54 = projection_state.field_2C;
    record->field_58 = record->field_20;
    record->field_5C = lbl_80349F38;
    record->field_60 = value_y;
    record->field_64 = (u32)-1;
    record->field_68 = projection_state.field_28;
    record->field_6C = lbl_80349F38;
    record->field_70 = record->field_20;
    record->field_74 = value_x;
    record->field_78 = lbl_80349F38;
    record->field_7C = (u32)-1;
    record->field_80 = projection_state.field_28;
    record->field_84 = projection_state.field_2C;
    record->field_88 = record->field_20;
    record->field_8C = value_x;
    record->field_90 = value_y;
    record->field_94 = (u32)-1;
}
