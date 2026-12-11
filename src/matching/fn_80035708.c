typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleEffectQuadBuildVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleEffectQuadBuildVec3;

typedef struct BattleEffectQuadBuildSource {
    BattleEffectQuadBuildVec3 *positions_00;
    u32 *colors_04;
    s16 *texcoords_08;
} BattleEffectQuadBuildSource;

typedef struct BattleEffectQuadBuildRecord {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} BattleEffectQuadBuildRecord;

typedef struct BattleEffectQuadBuildPoint {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} BattleEffectQuadBuildPoint;

extern const f32 lbl_80348578;
extern s32 render_submit_flags;

extern void effect_draw_coloured_strip(BattleEffectQuadBuildPoint *points, s32 count, s32 flag, s32 flags);
extern void effect_draw_textured_strip(void *resource, s16 index, BattleEffectQuadBuildRecord *records, s32 count, s32 flag,
                        s32 flags);

static inline void set_record(BattleEffectQuadBuildRecord *record, BattleEffectQuadBuildSource *source, s32 slot)
{
    s32 texcoord = slot * 2;

    record->x = source->positions_00[slot].x;
    record->y = source->positions_00[slot].y;
    record->z = source->positions_00[slot].z;
    record->u = lbl_80348578 * (f32)source->texcoords_08[texcoord];
    record->v = lbl_80348578 * (f32)source->texcoords_08[texcoord + 1];
    record->color = source->colors_04[slot];
}

void battle_draw_source_quad(void *resource, s16 index, BattleEffectQuadBuildSource *source, s32 textured)
{
    s32 indices[4] = { 0, 3, 1, 2 };
    BattleEffectQuadBuildPoint points[4];
    BattleEffectQuadBuildRecord records[4];
    s32 i;

    if (textured != 0) {
        BattleEffectQuadBuildRecord *record = records;

        for (i = 0; i < 4; i++) {
            set_record(record, source, indices[i]);
            record++;
        }
        effect_draw_textured_strip(resource, index, records, 4, 1, render_submit_flags);
    } else {
        for (i = 0; i < 4; i++) {
            BattleEffectQuadBuildPoint *point = &points[i];
            s32 slot = indices[i];

            point->x = source->positions_00[slot].x;
            point->y = source->positions_00[slot].y;
            point->z = source->positions_00[slot].z;
            point->color = source->colors_04[slot];
        }
        effect_draw_coloured_strip(points, 4, 1, render_submit_flags);
    }
}
