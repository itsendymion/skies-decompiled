typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef union Fn8009B6B8Word {
    u32 word;
    float value;
} Fn8009B6B8Word;

typedef struct Fn8009B6B8Pair {
    Fn8009B6B8Word first;
    Fn8009B6B8Word second;
} Fn8009B6B8Pair;

typedef struct Fn8009B6B8Value {
    u16 field_00;
    u8 pad_02[2];
    Fn8009B6B8Pair field_04;
    Fn8009B6B8Pair field_0C;
    Fn8009B6B8Pair field_14;
    u32 field_1C;
    u32 field_20;
    Fn8009B6B8Pair field_24;
    Fn8009B6B8Pair field_2C;
    Fn8009B6B8Pair field_34;
    Fn8009B6B8Pair field_3C;
    u32 field_44;
} Fn8009B6B8Value;

typedef struct Fn8009B6B8Record {
    Fn8009B6B8Pair field_00;
    Fn8009B6B8Pair field_08;
    Fn8009B6B8Pair field_10;
    Fn8009B6B8Pair field_18;
    Fn8009B6B8Pair field_20;
    Fn8009B6B8Pair field_28;
    Fn8009B6B8Pair field_30;
    u32 field_38;
    u32 field_3C;
} Fn8009B6B8Record;

extern const float lbl_80348CF8;
extern void *model_chunk_skip_known_header(void *value);
extern Fn8009B6B8Value *vertex_set_build(void *value);
extern void vertex_set_run_projection(Fn8009B6B8Value *value);
extern void vertex_set_run_second_projection(Fn8009B6B8Value *value);

int effect_cmd_vertex_projection(void *unused, u8 *object, Fn8009B6B8Record *record)
{
    int result = 0;
    Fn8009B6B8Value *value = *(Fn8009B6B8Value **)(object + 0x25C);

    if (value == 0) {
        value = vertex_set_build(model_chunk_skip_known_header(*(void **)(object + 0xE4)));
    }
    if (value != 0) {
        *(Fn8009B6B8Value **)(object + 0x25C) = value;
        value->field_00 = 1;
        value->field_04 = record->field_00;
        value->field_0C = record->field_08;
        value->field_14 = record->field_10;
        value->field_24 = record->field_18;
        *(float *)(object + 0x254) = value->field_24.first.value;
        *(float *)(object + 0x258) = value->field_24.second.value;
        value->field_2C = record->field_20;
        value->field_34 = record->field_28;
        value->field_3C = record->field_30;
        value->field_44 = record->field_38;
        *(float *)&value->field_20 = *(float *)&record->field_3C;
        *(float *)&value->field_1C = lbl_80348CF8;
        vertex_set_run_projection(value);
        *(u32 *)(object + 0x188) |= 2;
        result = 1;
    }

    return result;
}

int effect_cmd_vertex_second_projection(void *unused, u8 *object, Fn8009B6B8Record *record)
{
    int result = 0;
    Fn8009B6B8Value *value = *(Fn8009B6B8Value **)(object + 0x25C);

    if (value == 0) {
        value = vertex_set_build(model_chunk_skip_known_header(*(void **)(object + 0xE4)));
    }
    if (value != 0) {
        *(Fn8009B6B8Value **)(object + 0x25C) = value;
        value->field_00 = 0;
        value->field_04 = record->field_00;
        value->field_0C = record->field_08;
        value->field_14 = record->field_10;
        value->field_24 = record->field_18;
        *(float *)(object + 0x254) = value->field_24.first.value;
        *(float *)(object + 0x258) = value->field_24.second.value;
        value->field_2C = record->field_20;
        value->field_34 = record->field_28;
        value->field_3C = record->field_30;
        value->field_44 = record->field_38;
        *(float *)&value->field_20 = *(float *)&record->field_3C;
        *(float *)&value->field_1C = lbl_80348CF8;
        vertex_set_run_second_projection(value);
        *(u32 *)(object + 0x188) |= 2;
        result = 1;
    }

    return result;
}
