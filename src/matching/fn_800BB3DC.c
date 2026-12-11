typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct PutmodelExRestartPoseVec3 {
    f32 x;
    f32 y;
    f32 z;
} PutmodelExRestartPoseVec3;

typedef struct PutmodelExRestartPoseFrame {
    u8 pad_00[0x74];
    f32 scale_74;
} PutmodelExRestartPoseFrame;

typedef struct PutmodelExRestartPoseLink {
    u8 pad_00[0x10];
    PutmodelExRestartPoseFrame *frame_10;
} PutmodelExRestartPoseLink;

typedef struct PutmodelExRestartPoseObject {
    u8 pad_000[0x2C];
    s32 field_2C;
    u8 pad_030[0x20];
    PutmodelExRestartPoseVec3 position_50;
    u8 pad_05C[0x88];
    void *resource_E4;
    u8 pad_0E8[0x34];
    PutmodelExRestartPoseVec3 start_11C;
    u8 pad_128[0x48];
    s16 mode_170;
    u8 pad_172[4];
    s16 state_176;
    u8 pad_178[0x14];
    f32 float_18C;
    f32 scale_190;
    u8 pad_194[4];
    s32 field_198;
    u8 pad_19C[0x2C];
    PutmodelExRestartPoseLink *link_1C8;
    u8 pad_1CC[0x30];
    s16 depth_1FC;
    u8 pad_1FE[0x0A];
    s16 field_208;
    s16 field_20A;
    PutmodelExRestartPoseVec3 rotation_20C;
    u8 pad_218[5];
    u8 flag_21D;
    u8 pad_21E[0x2E];
    PutmodelExRestartPoseVec3 target_24C;
    u8 pad_258[4];
    void *handle_25C;
} PutmodelExRestartPoseObject;

typedef struct PutmodelExRestartPoseOwner {
    u8 pad_00[0x24];
    PutmodelExRestartPoseObject *object_24;
} PutmodelExRestartPoseOwner;

typedef struct PutmodelExRestartPoseRecord {
    s32 flags_00;
    s32 count_04;
    void **entries_08;
    s32 field_0C;
    s32 index_10;
    s32 cursor_14;
    u8 pad_18[0x10];
    PutmodelExRestartPoseVec3 position_28;
    PutmodelExRestartPoseVec3 rotation_34;
    u8 pad_40[0x24];
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    u8 pad_70[0x44];
    s32 field_B4;
    u8 pad_B8[0x46];
    s16 kind_FE;
} PutmodelExRestartPoseRecord;

extern const f32 lbl_80348F80;

extern s32 pair_table_second_word(void **entries, s32 index, s32 count);
extern void effect_object_resolve_placement(PutmodelExRestartPoseObject *object);
extern void *model_chunk_skip_known_header(void *resource);
extern void *model_uv_table_build(void *owner);

void putmodel_ex_restart_pose(PutmodelExRestartPoseOwner *owner, PutmodelExRestartPoseRecord *record)
{
    PutmodelExRestartPoseFrame *frame;
    PutmodelExRestartPoseObject *object;

    object = owner->object_24;
    frame = object->link_1C8->frame_10;
    if (record->flags_00 & 0x800) {
        object->state_176 = 0;
    } else {
        object->state_176 = 3;
    }
    record->flags_00 &= ~0x80;
    record->flags_00 &= ~1;
    record->flags_00 &= ~0x2000;
    record->cursor_14 = 0;
    record->field_0C = 0;
    if (record->count_04 > 1) {
        record->index_10 = pair_table_second_word(record->entries_08, record->cursor_14, record->count_04) + 1;
    } else {
        record->index_10 = -1;
    }
    object->flag_21D = 0;
    effect_object_resolve_placement(object);
    object->start_11C = object->position_50;
    record->position_28 = object->target_24C;
    record->rotation_34 = object->rotation_20C;
    record->field_6C = 0;
    record->field_68 = 0;
    record->field_64 = 0;
    object->field_20A = 0;
    object->field_208 = 0;
    record->field_B4 = object->field_2C;
    object->scale_190 = frame->scale_74;
    object->float_18C = lbl_80348F80;
    object->field_198 = 0;
    if (record->kind_FE == 1) {
        object->depth_1FC = -1;
    } else {
        object->depth_1FC = 0;
    }
    if (!(record->flags_00 & 4) && object->resource_E4 != 0 && object->handle_25C == 0) {
        object->handle_25C = model_uv_table_build(model_chunk_skip_known_header(object->resource_E4));
    }
}
