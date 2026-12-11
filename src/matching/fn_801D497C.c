typedef unsigned int u32;

typedef struct SpriteCopyDrawContextHeadRecord {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    float field_0C;
    float field_10;
    float field_14;
    float field_18;
} SpriteCopyDrawContextHeadRecord;

extern void *arena_allocate_tracked(unsigned int size);

SpriteCopyDrawContextHeadRecord *sprite_copy_draw_context_head(const SpriteCopyDrawContextHeadRecord *source)
{
    SpriteCopyDrawContextHeadRecord *result = arena_allocate_tracked(sizeof(SpriteCopyDrawContextHeadRecord));

    result->field_00 = source->field_00;
    result->field_04 = source->field_04;
    result->field_08 = source->field_08;
    result->field_0C = source->field_0C;
    result->field_10 = source->field_10;
    result->field_14 = source->field_14;
    result->field_18 = source->field_18;
    return result;
}
