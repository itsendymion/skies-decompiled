typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct LightEffectRecordCreateValue {
    u16 field_00;
    u16 field_02;
    float field_04;
    float field_08;
    float field_0C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
} LightEffectRecordCreateValue;

extern const float lbl_80348CF8;
extern const float lbl_80348CFC;
extern const float lbl_80348D00;
extern const float lbl_80348D04;
extern const float lbl_80348D08;
extern const float lbl_80348D0C;
extern const float lbl_80348D10;

extern void *model_chunk_skip_known_header(void *value);
extern LightEffectRecordCreateValue *vertex_set_build(void *value);
extern void vertex_set_run_second_projection(LightEffectRecordCreateValue *value);

void light_effect_record_create(u8 *object)
{
    LightEffectRecordCreateValue *value = vertex_set_build(model_chunk_skip_known_header(*(void **)(object + 0xE4)));

    if (value != 0) {
        *(LightEffectRecordCreateValue **)(object + 0x25C) = value;
        value->field_00 = 0;
        value->field_04 = *(float *)(object + 0x38);
        value->field_08 = *(float *)(object + 0x3C);
        value->field_0C = *(float *)(object + 0x40);
        value->field_18 = lbl_80348CF8;
        value->field_10 = lbl_80348CF8;
        value->field_1C = lbl_80348CF8;
        value->field_14 = lbl_80348CFC;
        value->field_24 = lbl_80348D00;
        value->field_28 = lbl_80348D04;
        value->field_34 = lbl_80348D08;
        value->field_30 = lbl_80348D08;
        value->field_2C = lbl_80348D08;
        value->field_40 = lbl_80348D0C;
        value->field_3C = lbl_80348D0C;
        value->field_38 = lbl_80348D0C;
        value->field_20 = lbl_80348D10;
        vertex_set_run_second_projection(value);
        *(u32 *)(object + 0x188) |= 2;
    }
}
