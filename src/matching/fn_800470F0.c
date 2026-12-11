typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleDrawFadedQuadVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleDrawFadedQuadVec3;

typedef struct BattleDrawFadedQuadColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} BattleDrawFadedQuadColor;

typedef struct BattleDrawFadedQuadTexcoord {
    s16 u;
    s16 v;
} BattleDrawFadedQuadTexcoord;

typedef struct BattleDrawFadedQuadInput {
    u8 pad_00[4];
    BattleDrawFadedQuadVec3 positions[4];
    s16 index_34;
    u8 pad_36[2];
    u32 field_38;
    BattleDrawFadedQuadColor colors[4];
    BattleDrawFadedQuadTexcoord texcoords[4];
    void *resource;
} BattleDrawFadedQuadInput;

typedef struct BattleDrawFadedQuadObject {
    u8 pad_00[0x6C];
    BattleDrawFadedQuadColor colors_6C[4];
    u8 pad_7C[4];
    u32 field_80;
} BattleDrawFadedQuadObject;

extern const f32 lbl_803486A4;

extern void battle_render_set_blend_from_flags(u32 arg);
extern void battle_draw_quad_record(BattleDrawFadedQuadInput *input);

void battle_draw_faded_quad(BattleDrawFadedQuadObject *object, BattleDrawFadedQuadVec3 *position, void *resource, BattleDrawFadedQuadTexcoord *texcoords, f32 fade, BattleDrawFadedQuadVec3 *scales)
{
    BattleDrawFadedQuadInput input;
    s16 i;
    s16 offset;
    s16 red;

    input.field_38 = 0;
    input.index_34 = 0;
    input.resource = resource;
    offset = (s16)(lbl_803486A4 * fade);
    for (i = 0; i < 4; i++) {
        BattleDrawFadedQuadVec3 *scale = &scales[i];
        BattleDrawFadedQuadVec3 *out = &input.positions[i];
        BattleDrawFadedQuadTexcoord *uv = &input.texcoords[i];
        BattleDrawFadedQuadTexcoord *in = &texcoords[i];

        out->x = position->x * scale->x;
        out->y = position->y * scale->y;
        out->z = position->z * scale->z;
        red = object->colors_6C[i].red + offset;
        if (red < 0) {
            red = 0;
        }
        if (red > 255) {
            red = 255;
        }
        if (red > object->colors_6C[i].red) {
            red = object->colors_6C[i].red;
        }
        input.colors[i].red = red;
        input.colors[i].green = object->colors_6C[i].green;
        input.colors[i].blue = object->colors_6C[i].blue;
        input.colors[i].alpha = object->colors_6C[i].alpha;
        uv->u = in->u;
        uv->v = in->v;
    }
    battle_render_set_blend_from_flags(object->field_80);
    battle_draw_quad_record(&input);
}
