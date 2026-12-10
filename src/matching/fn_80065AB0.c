typedef unsigned int u32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Rotation {
    int x, y, z;
} Rotation;

typedef struct Entry {
    u32 field00;
    u32 field04;
    u32 flags;
    u32 field0c;
    u32 field10;
    float step;
} Entry;

typedef struct RenderState {
    float visibility;
    float field_04;
    float field_08;
    float field_0C;
    char unknown_10[8];
    u32 word_18;
    u32 word_1C;
    char unknown_20[8];
    int flag_28;
    u32 word_2C;
    int flag_30;
} RenderState;
typedef struct Payload {
    char unknown_00[0x6];
    s16 type;
    char unknown_08[0x54];
    void * animation;
    void * secondary;
    char unknown_64[0x4];
    float position;
    float step;
    int changed;
    u32 inline_primary[4];
    u32 inline_secondary[4];
    char unknown_94[0x48];
    Entry * entries;
    char unknown_e0[0x8];
    s16 previous_index;
    s16 index;
    u32 flags;
    char unknown_f0[0x64];
    void * resource;
    char unknown_158[0xc];
    RenderState render;
    char unknown_198[0x5c];
    void * model;
    char unknown_1f8[0x4];
    void * matrix;
} Payload;
typedef struct Container {
    char unknown_00[0x8];
    void * model;
    char unknown_0c[0x10];
    Vec position;
    Rotation rotation;
    Vec scale;
    char unknown_40[0x4];
    u8 mode;
    char unknown_45[0x7];
    Payload * payload;
} Container;
typedef struct Object {
    char unknown_00[0x24];
    Container * container;
} Object;
typedef struct Global {
    char unknown_00[0x8];
    Vec translation;
    char unknown_14[0xc];
    float height;
    char unknown_24[0x4];
    float yaw;
    char unknown_2c[0x10];
    Vec rotation;
    char unknown_48[0x8];
    float roll;
    char unknown_54[0x18];
    float visibility;
    char unknown_70[0xc];
    u32 flags;
    char unknown_80[0xe];
    s16 mode;
    s16 object_id;
} Global;
extern Object *battle_character_find_by_id_or_first(signed char);
extern int render_texture_select_list(void *);
extern void battle_vector_copy(Vec *,Vec *);
extern void battle_vector_copy_words(Rotation *,Rotation *);
extern void battle_cut_camera_sync_yaw(Object *,Object *);
extern int render_matrix_push(void),render_matrix_pop(void),battle_character_push_draw_context(RenderState *);
extern void light_bank1_to_view_space(void),light_bank2_to_view_space(void),battle_character_pop_draw_context(void);
extern Global *battle_cut_record;

extern Object *battle_character_find_by_id_or_first(signed char id);
extern int render_texture_select_list(void *model);
extern void battle_vector_copy(Vec *src, Vec *dst);
extern void battle_vector_copy_words(Rotation *src, Rotation *dst);
extern void battle_cut_camera_sync_yaw(Object *object, Object *other);
extern int render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern int battle_character_push_draw_context(RenderState *render);
extern void battle_character_pop_draw_context(void);
extern int render_matrix_pop(void);
extern void render_matrix_multiply(void *matrix_stack, void *matrix);
extern void render_matrix_translate(void *matrix_stack, float x, float y, float z);
extern void render_matrix_scale(void *matrix_stack, float x, float y, float z);
extern void render_matrix_rotate_zyx(void *matrix_stack, int x, int y, int z);
extern void render_matrix_rotate_y(void *matrix_stack, int angle);
extern void render_matrix_rotate_z(void *matrix_stack, int angle);
extern void battle_model_dispatch_op3_scalar_alt(void *resource, void *primary, void *secondary, float position, int mode);
extern void battle_model_dispatch_op3_scalar(void *resource, void *primary, void *secondary, float position, int mode);
/* Caller-side order puts the float before the mode (ABI-identical to the
   accepted definition battle_model_dispatch_op2(void *, void *, int, float)); retail loads
   f1 before r5 at the only call site. */
extern void battle_model_dispatch_op2(void *resource, void *primary, float position, int mode);
extern void battle_model_dispatch_op2_scalar(void *resource, void *primary, float position, int mode);
extern void battle_model_dispatch_op2_scalar_alt(void *resource, void *primary, float position, int mode);
extern void battle_model_dispatch_op1(void *resource, int mode);
extern void battle_character_draw_shadow_pass(Object *object, Payload *payload, Container *container);
extern void battle_cut_advance_animation_frame(Object *object, s16 index);
extern void battle_character_restart_looping_motion(Object *object);

static inline int special_type(s16 type)
{
    switch (type) {
    case 26:
    case 27:
    case 28:
        return 1;
    default:
        return 0;
    }
}

static inline int fixed_type(s16 type)
{
    switch (type) {
    case 4:
    case 5:
    case 8:
        return 1;
    default:
        return 0;
    }
}

void battle_cut_draw_character(Object *object, s16 index)
{
    Object *other;
    Container *container;
    Payload *payload;
    Container *other_container;
    Payload *other_payload;
    Vec position;
    Rotation rotation;
    float visibility;

    container = object->container;
    payload = container->payload;
    other = battle_character_find_by_id_or_first((signed char)battle_cut_record->object_id);
    other_container = other->container;
    other_payload = other->container->payload;

    if (battle_cut_record->mode & 3) {
        if (other_payload->model) {
            render_texture_select_list(other_payload->model);
        } else {
            render_texture_select_list(container->model);
        }
    } else {
        render_texture_select_list(container->model);
    }

    payload->index = index;
    if (other_payload->render.visibility < 0.0f && !(battle_cut_record->flags & 0x10000000)) {
        payload->render.visibility = other_payload->render.visibility;
    } else {
        payload->render.visibility = battle_cut_record->visibility;
    }
    visibility = payload->render.visibility;

    if (!(battle_cut_record->flags & 0x02000000)) {
        battle_vector_copy(&other_container->position, &position);
    } else {
        battle_vector_copy(&container->position, &position);
    }

    if (special_type(payload->type) == 1) {
        battle_vector_copy_words(&other_container->rotation, &container->rotation);
    } else if (payload->type != 6 && payload->type != 19 && fixed_type(payload->type) != 1) {
        battle_cut_camera_sync_yaw(object, other);
    }
    battle_vector_copy_words(&container->rotation, &rotation);

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    if (battle_character_push_draw_context(&payload->render)) {
        if (payload->matrix) {
            render_matrix_multiply(0, payload->matrix);
        } else {
            render_matrix_translate(0, position.x, position.y, position.z);
            render_matrix_rotate_zyx(0, rotation.x, rotation.y, rotation.z);
            render_matrix_translate(0, 0.0f, battle_cut_record->height, 0.0f);
            render_matrix_rotate_y(0, (int)(182.04445f * battle_cut_record->yaw));
            render_matrix_translate(0, battle_cut_record->translation.x, battle_cut_record->translation.y,
                        battle_cut_record->translation.z);
            render_matrix_rotate_zyx(0, (int)(182.04445f * battle_cut_record->rotation.x),
                        (int)(182.04445f * battle_cut_record->rotation.y),
                        (int)(182.04445f * battle_cut_record->rotation.z));
            render_matrix_rotate_z(0, (int)(182.04445f * battle_cut_record->roll));
        }
        render_matrix_scale(0, container->scale.x, container->scale.y, container->scale.z);

        if (payload->flags & 0x80000000) {
            if (payload->secondary) {
                if (visibility > -1.0f) {
                    battle_model_dispatch_op3_scalar_alt(payload->resource, payload->inline_primary, payload->inline_secondary,
                                payload->position, container->mode);
                }
            } else if ((payload->entries[index].flags & 0x00200000) ||
                       (payload->entries[payload->previous_index].flags & 0x00200000)) {
                if (visibility > -1.0f) {
                    battle_model_dispatch_op2(payload->resource, payload->inline_primary, payload->position,
                                container->mode);
                }
            } else {
                if (visibility > -1.0f) {
                    battle_model_dispatch_op2_scalar(payload->resource, payload->inline_primary, payload->position,
                                container->mode);
                }
            }
            payload->position += payload->step;
            if (payload->position > 1.0f) {
                payload->position = 1.0f;
            }
        } else if (payload->animation) {
            if (payload->secondary) {
                if (visibility > -1.0f) {
                    battle_model_dispatch_op3_scalar(payload->resource, payload->animation, payload->secondary,
                                payload->position, container->mode);
                }
            } else {
                if (visibility > -1.0f) {
                    battle_model_dispatch_op2_scalar_alt(payload->resource, payload->animation, payload->position,
                                container->mode);
                }
                if (payload->flags & 0x02000000) {
                    battle_character_draw_shadow_pass(object, payload, container);
                }
            }
            battle_cut_advance_animation_frame(object, index);
        } else {
            battle_model_dispatch_op1(payload->resource, container->mode);
            payload->changed = 1;
        }
        battle_character_pop_draw_context();
    }
    render_matrix_pop();

    if (payload->changed && (payload->flags & 1)) {
        payload->flags &= ~1u;
        battle_character_restart_looping_motion(object);
    }
}
