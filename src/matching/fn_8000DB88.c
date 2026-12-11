typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleEffectQuadStepAtlasVertex {
    s16 index_00;
    s16 u_02;
    s16 v_04;
} BattleEffectQuadStepAtlasVertex;

typedef struct BattleEffectQuadStepAtlasMesh {
    u8 pad_00[0x18];
    BattleEffectQuadStepAtlasVertex vertices_18[4];
} BattleEffectQuadStepAtlasMesh;

typedef struct BattleEffectQuadStepAtlasObject {
    u8 pad_00[4];
    BattleEffectQuadStepAtlasMesh *mesh_04;
} BattleEffectQuadStepAtlasObject;

typedef struct BattleEffectQuadStepAtlasOwner {
    u8 pad_00[4];
    BattleEffectQuadStepAtlasObject *object_04;
} BattleEffectQuadStepAtlasOwner;

typedef struct BattleEffectQuadStepAtlasPayload {
    s16 width_00;
    s16 height_02;
    s16 extent_04;
    s16 count_06;
    s16 delay_08;
    s16 tick_0A;
    s16 frame_0C;
} BattleEffectQuadStepAtlasPayload;

typedef struct BattleEffectQuadStepAtlasInner {
    BattleEffectQuadStepAtlasOwner *owner_00;
    u8 pad_04[0x48];
    BattleEffectQuadStepAtlasPayload *payload_4C;
} BattleEffectQuadStepAtlasInner;

typedef struct BattleEffectQuadStepAtlasTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleEffectQuadStepAtlasInner *inner_24;
} BattleEffectQuadStepAtlasTask;

extern void fn_80232E94(void *address, u32 length);
extern void fn_8024DA8C(void);

void battle_effect_quad_step_atlas(BattleEffectQuadStepAtlasTask *task)
{
    BattleEffectQuadStepAtlasInner *inner = task->inner_24;
    BattleEffectQuadStepAtlasPayload *payload = inner->payload_4C;
    BattleEffectQuadStepAtlasOwner *owner = inner->owner_00;
    BattleEffectQuadStepAtlasMesh *mesh;
    s16 previous;
    s16 frame;
    s32 per_row;
    s32 per_column;
    s16 cell_width;
    s16 cell_height;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s16 old_u;
    s16 old_v;
    s32 i;

    if (owner == 0) {
        task->state_19 = 3;
    }

    switch (task->state_19) {
    case 0:
        if (payload->frame_0C == payload->count_06 - 1) {
            if (payload->tick_0A >= payload->delay_08) {
                payload->tick_0A = 0;
            } else {
                payload->tick_0A++;
                return;
            }
        }
        previous = payload->frame_0C;
        payload->tick_0A = 0;
        payload->frame_0C++;
        if (payload->frame_0C >= payload->count_06) {
            payload->frame_0C = 0;
        }
        frame = payload->frame_0C;

        mesh = owner->object_04->mesh_04;
        cell_width = payload->width_00 * (256 / payload->extent_04);
        per_row = payload->extent_04 / payload->width_00;
        left = cell_width * (frame % per_row);
        right = left + (cell_width - 1);
        cell_height = payload->height_02 * (256 / payload->extent_04);
        per_column = payload->extent_04 / payload->height_02;
        top = cell_height * (frame / per_column);
        bottom = top + (cell_height - 1);
        old_u = payload->width_00 / 2 + cell_width * (previous % per_row);
        old_v = payload->height_02 / 2 + cell_height * (previous / per_column);

        /* Move each corner to the new cell's edge on the side it held in the old cell. */
        for (i = 0; i < 4; i++) {
            if (mesh->vertices_18[i].u_02 <= old_u) {
                mesh->vertices_18[i].u_02 = left;
            } else {
                mesh->vertices_18[i].u_02 = right;
            }
            if (mesh->vertices_18[i].v_04 <= old_v) {
                mesh->vertices_18[i].v_04 = top;
            } else {
                mesh->vertices_18[i].v_04 = bottom;
            }
        }

        fn_80232E94(owner->object_04->mesh_04,
                    (u32)&mesh->vertices_18[3].v_04 - (u32)owner->object_04->mesh_04);
        fn_8024DA8C();
        break;
    case 3:
        task->flags_18 |= 0x40;
        break;
    }
}
