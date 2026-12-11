typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AnimatedTextureActorSetupResource AnimatedTextureActorSetupResource;
typedef struct AnimatedTextureActorSetupObject AnimatedTextureActorSetupObject;
typedef struct AnimatedTextureActorSetupInner AnimatedTextureActorSetupInner;
typedef struct AnimatedTextureActorSetupRecord AnimatedTextureActorSetupRecord;
typedef struct AnimatedTextureActorSetupState AnimatedTextureActorSetupState;

struct AnimatedTextureActorSetupResource {
    void *parser_00;
    u8 pad_04[0x0C];
    void *model_10;
    u32 ready_14;
    u8 pad_18[4];
    s16 width_1C;
    s16 height_1E;
};

struct AnimatedTextureActorSetupRecord {
    s16 count_00;
    s16 value_02;
    s32 entries_04[1];
};

struct AnimatedTextureActorSetupInner {
    u32 count_00;
    u8 pad_04[0x20];
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    AnimatedTextureActorSetupRecord records_30[1];
};

struct AnimatedTextureActorSetupObject {
    u8 pad_00[0x10];
    AnimatedTextureActorSetupInner *inner_10;
    u8 pad_14[0x0C];
    void *field_20;
};

struct AnimatedTextureActorSetupState {
    u8 pad_000[0xE4];
    void *field_E4;
    u8 pad_0E8[0x18];
    void *field_100;
    u8 pad_104[0xA8];
    AnimatedTextureActorSetupResource *resource_1AC;
    void *model_1B0;
    u8 pad_1B4[0x14];
    AnimatedTextureActorSetupObject *object_1C8;
    u8 pad_1CC[0x30];
    s16 parser_mode_1FC;
    s16 table_index_1FE;
    s16 table_frame_200;
    s16 value_202;
    u8 pad_204[0x58];
    s16 *table_25C;
    void *animation_260;
};

extern int field_object_register_textures(AnimatedTextureActorSetupState *state);
extern int object_textures_register(AnimatedTextureActorSetupState *state);
extern void texcoord_clear_tree_flags(void *resource);
extern void *arena_allocate_tracked(s32 size);
extern void texture_slot_init_buffers(AnimatedTextureActorSetupResource *resource, void *field_E4,
                        void *field_100, void *field_20);
extern void *texture_slot_allocate_placeholder(AnimatedTextureActorSetupResource *resource);
extern void texture_slot_free_buffers(AnimatedTextureActorSetupResource *resource);
extern void arena_free_list0_clone(AnimatedTextureActorSetupResource *resource);
extern void *command_record_find_key(AnimatedTextureActorSetupRecord *record, s16 value);
extern void keyframe_animation_start(void *animation, void *data, u32 length, s32 mode);

void animated_texture_actor_setup(AnimatedTextureActorSetupState *state) {
    AnimatedTextureActorSetupObject *object;
    AnimatedTextureActorSetupInner *inner;
    s32 has_resource;

    object = state->object_1C8;
    inner = object->inner_10;
    has_resource = 0;
    if (field_object_register_textures(state) != 0) {
        has_resource = 1;
    } else if (object_textures_register(state) != 0) {
        has_resource = 1;
        object = 0;
    }

    if (has_resource != 0) {
        texcoord_clear_tree_flags(state->field_E4);
        state->resource_1AC = (AnimatedTextureActorSetupResource *)arena_allocate_tracked(0x20);
        if (state->resource_1AC != 0) {
            state->resource_1AC->parser_00 = 0;
            if (inner->count_00 > 0xA) {
                state->parser_mode_1FC = (s16)inner->field_2C;
                state->value_202 = 1;
                state->resource_1AC->width_1C = (s16)inner->field_24;
                state->resource_1AC->height_1E = (s16)inner->field_28;
                if (state->resource_1AC->width_1C > 0 &&
                    state->resource_1AC->height_1E > 0) {
                    if (object != 0) {
                        texture_slot_init_buffers(state->resource_1AC, state->field_E4,
                                    state->field_100, object->field_20);
                    } else {
                        texture_slot_init_buffers(state->resource_1AC, state->field_E4,
                                    state->field_100, state->field_100);
                    }
                }
            }
            state->model_1B0 = 0;
            if (state->resource_1AC->parser_00 != 0 &&
                state->resource_1AC->ready_14 != 0) {
                state->model_1B0 = texture_slot_allocate_placeholder(state->resource_1AC);
            }
            if (state->model_1B0 == 0) {
                texture_slot_free_buffers(state->resource_1AC);
                arena_free_list0_clone(state->resource_1AC);
                state->resource_1AC = 0;
            }
        }
    }

    {
        AnimatedTextureActorSetupRecord *record;
        s32 *payload;
        if (state->object_1C8->inner_10->count_00 > 0xB) {
            record = (AnimatedTextureActorSetupRecord *)command_record_find_key(
                &state->object_1C8->inner_10->records_30[0], 2);
        } else {
            record = 0;
        }
        if (record != 0) {
            payload = record->entries_04;
            if (record->count_00 == (((payload[0] - 1) << 2) + 8) / 4) {
                if (state->model_1B0 != 0) {
                    state->animation_260 = payload;
                    keyframe_animation_start(state->model_1B0, &payload[1], payload[0], 1);
                }
            }
        }
    }

    {
        AnimatedTextureActorSetupRecord *record;
        s16 *table;
        if (state->object_1C8->inner_10->count_00 > 0xB) {
            record = (AnimatedTextureActorSetupRecord *)command_record_find_key(
                &state->object_1C8->inner_10->records_30[0], 3);
        } else {
            record = 0;
        }
        if (record != 0) {
            table = (s16 *)record->entries_04;
            if (record->count_00 == (((table[0] - 1) << 2) + 8) / 4) {
                state->table_25C = table;
                state->table_index_1FE = 0;
                state->value_202 = table[2];
                state->table_frame_200 = table[3];
            }
        }
    }
}
