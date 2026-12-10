typedef signed int s32;

typedef struct EffectVector {
    float x;
    float y;
    float z;
    float w;
} EffectVector;

extern EffectVector scene_diffuse_offset;
extern s32 forced_strip_set_mask;
extern s32 forced_strip_keep_mask;
extern s32 chunk_draw_flags;
extern s32 transformed_vertices;

void effect_system_reset(s32 owner)
{
    EffectVector *vector = &scene_diffuse_offset;

    transformed_vertices = owner;
    chunk_draw_flags = 0;
    forced_strip_keep_mask = -1;
    forced_strip_set_mask = 0;
    vector->x = 255.0f;
    vector->y = 0.0f;
    vector->z = 0.0f;
    vector->w = 0.0f;
}
