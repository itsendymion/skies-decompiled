/* actor_node_pose_sample: sample an object's animated pose (optionally blended with its
 * secondary animation and composed with an attachment's offsets) and return it
 * as a position/rotation pair or through the matrix stack.
 * GC/1.3, -use_lmw_stmw on -opt nocse.
 *
 * */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct Vec {
    float x, y, z;
} Vec;
typedef struct Angles {
    s32 x, y, z;
} Angles;
typedef struct Object Object;
typedef struct Node Node;
typedef struct ModelRoot {
    u8 header[8];
} ModelRoot;
typedef struct Anim {
    void *tracks;
    u32 frames;
    u16 channels, flags;
} Anim;
typedef struct ResourceTable {
    u8 unknown[0x48];
    void *field48, *field4C;
} ResourceTable;
typedef struct Resource {
    u8 unknown[0x10];
    ResourceTable *table;
} Resource;
typedef struct Attachment {
    u8 unknown[0x18];
    u8 flags, kind;
    u8 gap[0xA];
    Object *object;
} Attachment;
typedef struct AttachmentHolder {
    u32 unknown;
    Attachment *attachment;
} AttachmentHolder;
/* Output record read by ninja_tree_find_nth/fn_8009ED04 (words 0 and 1). The third
 * pointer is never set or read here; retail's frame reserves it (record at
 * sp+0x08..0x14, first triplet at sp+0x14). */
typedef struct Outputs {
    Vec *position;
    Angles *rotation;
    Vec *scale;
} Outputs;
struct Object {
    u8 unknown_000[0x38];
    Vec position;
    Angles rotation;
    Vec scale;
    u8 unknown_05C[0xC];
    Angles offset_rotation;
    u8 unknown_074[0x40];
    Vec extra_position;
    Angles extra_rotation;
    u8 unknown_0CC[0x18];
    ModelRoot *model;
    Anim *animation;
    u8 unknown_0EC[0x4];
    Anim *secondary_animation;
    u8 unknown_0F4[0x10];
    Vec local_position;
    Angles local_rotation;
    u8 unknown_11C[0xC];
    Vec offset_position;
    u8 unknown_134[0x38];
    s16 extra_transform;
    u8 unknown_16E[0x1E];
    float frame;
    u8 unknown_190[0xC];
    s32 disable_secondary;
    float secondary_frame;
    float blend;
    u8 unknown_1A8[0x20];
    Resource *resource;
    u8 unknown_1CC[0xC];
    AttachmentHolder *attachment_holder;
    u8 unknown_1DC[0x30];
    Angles attachment_rotation;
    u8 unknown_218[0x34];
    Vec attachment_position;
    u8 unknown_258[0x8];
    Attachment *attachment;
};
extern s32 pose_sample_rest_only, pose_sample_add_attachment;
extern u32 actor_model_class;
extern u32 pose_sample_channels, ninja_tree_node_counter;
extern Node *ninja_tree_found_node;
extern float ninja_tree_node_matrix[16], ninja_tree_rotation_matrix[16];
extern const float lbl_80348D70, lbl_80348D74;
extern const Vec actor_node_pose_origin;
extern void render_matrix_set_identity(void *);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_pop(void);
extern void motion_sampler_select(Anim *, float);
extern Node *ninja_tree_find_nth(Node *, s32, u32, Outputs *);
extern Node *ninja_tree_find_marker_colour(Node *, s32, u32, Outputs *);
extern u32 motion_sample_first_node(Anim *, Vec *, Angles *, Vec *, float);
extern void render_matrix_current_translate(const Vec *);
extern void render_matrix_current_rotate_euler(const Angles *, s32);
extern void render_matrix_transform_point(void *, const Vec *, Vec *);
extern void matrix_rotation_angles_zyx(void *, Angles *);

static inline s32 attachment_category(Object *object)
{
    AttachmentHolder *holder;
    Attachment *attachment;

    if (object != 0 && (holder = object->attachment_holder) != 0 &&
        (attachment = holder->attachment) != 0) {
        switch (attachment->kind) {
        case 1:
            return 0;
        case 2:
            return 1;
        default:
            return 2;
        }
    }
    return 2;
}

/* Use unsigned arithmetic for the retail 32-bit wrap, then the compiler's
 * signed-word interpretation. No signed-overflow assumption is required. */
static inline s32 word_add(s32 a, s32 b)
{
    return (s32)((u32)a + (u32)b);
}
static inline s32 word_sub(s32 a, s32 b)
{
    return (s32)((u32)a - (u32)b);
}

static inline void add_angles(Angles *a, const Angles *b)
{
    a->x = word_add(a->x, b->x);
    a->y = word_add(a->y, b->y);
    a->z = word_add(a->z, b->z);
}
static inline void scale_position(Vec *p, const Vec *scale)
{
    p->x *= scale->x;
    p->y *= scale->y;
    p->z *= scale->z;
}
static inline void offset_position(Vec *p, const Vec *offset)
{
    p->x += offset->x;
    p->y += offset->y;
    p->z += offset->z;
}

#pragma fp_contract on
Node *actor_node_pose_sample(Object *object, u32 mode, Vec *position_out, Angles *rotation_out)
{
    Object *selected;
    Object *restore = 0;
    Attachment *attachment;
    Node *node = 0;
    s32 selector;
    s32 object_transform = 0;
    s32 local_transform = 0;
    s32 indexed = 0;
    Vec sampled_position, position, secondary_position, sampled_scale;
    Angles sampled_rotation, rotation, secondary_rotation;
    Outputs outputs;
    float weight;

    if (object == 0)
        return 0;
    attachment = object->attachment_holder != 0 ? object->attachment_holder->attachment : 0;
    selected = object;
    if (object->model != 0)
        node = (Node *)(object->model + 1);
    if (object->animation != 0)
        selector = (object->animation->flags >> 6) & 3;
    else
        selector = 0;
    ninja_tree_found_node = 0;
    render_matrix_set_identity(ninja_tree_node_matrix);
    render_matrix_set_identity(ninja_tree_rotation_matrix);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    if (mode & 0x80000000U) {
        mode &= 0x7FFFFFFFU;
        object_transform = 1;
    }
    if (mode & 0x40000000U) {
        mode &= 0x3FFFFFFFU; /* bit 31 is already clear here */
        local_transform = 1;
    }

    if (object->animation == 0) {
        pose_sample_rest_only = 1;
        pose_sample_channels = 3;
        if (attachment != 0) {
            switch (actor_model_class) {
            case 3:
                if (mode == 3 && attachment_category(object) == 1) {
                    Attachment *linked = attachment->object->attachment;
                    if (linked != 0) {
                        if (!(linked->flags & 0x40)) {
                            selected = linked->object;
                            restore = object;
                            pose_sample_add_attachment = 1;
                        } else
                            pose_sample_add_attachment = 0;
                    }
                }
                break;
            case 4:
                if (mode == 3 && attachment_category(object) == 1) {
                    restore = object;
                    pose_sample_add_attachment = 1;
                } else
                    pose_sample_add_attachment = 0;
                break;
            }
        }
    } else {
        switch (actor_model_class) {
        case 1:
            pose_sample_rest_only = 1;
            pose_sample_channels = object->animation->channels;
            break;
        case 2:
            pose_sample_rest_only = 0;
            motion_sampler_select(object->animation, object->frame);
            pose_sample_channels = object->animation->channels;
            if (object->resource->table->field48 == 0 && mode != 4)
                mode = 3;
            break;
        case 3:
            pose_sample_rest_only = 0;
            if (attachment != 0 && mode != 4 && attachment_category(object) == 1) {
                Attachment *linked = attachment->object->attachment;
                if (linked != 0 && !(linked->flags & 0x40)) {
                    restore = object;
                    selected = linked->object;
                    if (object->resource->table->field4C != 0)
                        pose_sample_add_attachment = 1;
                    else
                        pose_sample_add_attachment = 0;
                }
            }
            motion_sampler_select(selected->animation, selected->frame);
            pose_sample_channels = selected->animation->channels;
            if (object->resource->table->field4C == 0 && mode != 4)
                mode = 3;
            break;
        case 4:
            pose_sample_rest_only = 0;
            if (attachment != 0) {
                selected = attachment->object;
                restore = selected;
                if (mode != 4 && object->resource->table->field4C == 0)
                    pose_sample_add_attachment = 0;
                else
                    pose_sample_add_attachment = 1;
            }
            motion_sampler_select(selected->animation, selected->frame);
            pose_sample_channels = selected->animation->channels;
            if (object->resource->table->field4C == 0 && mode != 4)
                mode = 3;
            break;
        default:
            pose_sample_rest_only = 0;
            motion_sampler_select(object->animation, object->frame);
            pose_sample_channels = object->animation->channels;
            break;
        }
    }
    if (mode >= 1000) {
        indexed = 1;
        mode -= 1000;
    }
    position.x = position.y = position.z = lbl_80348D70;
    rotation.x = rotation.y = rotation.z = 0;
    outputs.position = &position;
    outputs.rotation = &rotation;
    if (indexed) {
        ninja_tree_node_counter = 0;
        ninja_tree_find_nth(node, selector, mode, &outputs);
    } else {
        switch (mode) {
        case 0:
            ninja_tree_find_marker_colour(node, selector, 0xFF0000, &outputs);
            break;
        case 1:
            ninja_tree_find_marker_colour(node, selector, 0xFF00, &outputs);
            break;
        case 2:
            ninja_tree_find_marker_colour(node, selector, 0xFF, &outputs);
            break;
        case 3:
            if (pose_sample_rest_only == 0) {
                u16 mask = motion_sample_first_node(selected->animation, &sampled_position, &sampled_rotation,
                                       &sampled_scale, selected->frame);
                if (mask & 1)
                    position = sampled_position;
                if (mask & 2)
                    rotation = sampled_rotation;
            }
            break;
        case 4:
            break;
        }
    }
    if (selected->disable_secondary == 0 && selected->secondary_animation != 0) {
        Node *secondary_node;
        s32 secondary_selector;
        render_matrix_set_identity(ninja_tree_node_matrix);
        render_matrix_set_identity(ninja_tree_rotation_matrix);
        if (pose_sample_rest_only == 0 && selected->secondary_animation != 0) {
            motion_sampler_select(selected->secondary_animation, selected->secondary_frame);
            pose_sample_channels = selected->secondary_animation->channels;
        } else
            pose_sample_rest_only = 1;
        secondary_node = (Node *)(selected->model + 1);
        secondary_selector =
            selected->secondary_animation != 0 ? (selected->secondary_animation->flags >> 6) & 3 : 0;
        ninja_tree_found_node = 0;
        secondary_position.x = secondary_position.y = secondary_position.z = lbl_80348D70;
        secondary_rotation.x = secondary_rotation.y = secondary_rotation.z = 0;
        outputs.position = &secondary_position;
        outputs.rotation = &secondary_rotation;
        if (indexed) {
            ninja_tree_node_counter = 0;
            ninja_tree_find_nth(secondary_node, secondary_selector, mode, &outputs);
        } else {
            switch (mode) {
            case 0:
                ninja_tree_find_marker_colour(secondary_node, secondary_selector, 0xFF0000, &outputs);
                break;
            case 1:
                ninja_tree_find_marker_colour(secondary_node, secondary_selector, 0xFF00, &outputs);
                break;
            case 2:
                ninja_tree_find_marker_colour(secondary_node, secondary_selector, 0xFF, &outputs);
                break;
            case 3:
                if (pose_sample_rest_only == 0) {
                    u16 mask = motion_sample_first_node(selected->animation, &sampled_position, &sampled_rotation,
                                           &sampled_scale, selected->frame);
                    if (mask & 1)
                        secondary_position = sampled_position;
                    if (mask & 2)
                        secondary_rotation = sampled_rotation;
                }
                break;
            case 4:
                break;
            }
        }
        weight = lbl_80348D74 - selected->blend;
        position.x += (secondary_position.x - position.x) * weight;
        position.y += (secondary_position.y - position.y) * weight;
        position.z += (secondary_position.z - position.z) * weight;
        rotation.x = (s32)((float)word_sub(secondary_rotation.x, rotation.x) * weight + (float)rotation.x);
        rotation.y = (s32)((float)word_sub(secondary_rotation.y, rotation.y) * weight + (float)rotation.y);
        rotation.z = (s32)((float)word_sub(secondary_rotation.z, rotation.z) * weight + (float)rotation.z);
    }
    render_matrix_pop();
    if (restore != 0) {
        if (pose_sample_add_attachment != 0) {
            scale_position(&position, &selected->scale);
            if (actor_model_class == 3) {
                offset_position(&position, &selected->attachment_position);
                add_angles(&rotation, &selected->attachment_rotation);
            } else {
                offset_position(&position, &selected->offset_position);
                add_angles(&rotation, &selected->offset_rotation);
            }
        } else {
            if (actor_model_class == 3) {
                position = selected->attachment_position;
                add_angles(&rotation, &selected->attachment_rotation);
            } else {
                position = selected->offset_position;
                add_angles(&rotation, &selected->offset_rotation);
            }
        }
    } else
        scale_position(&position, &selected->scale);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    if (restore != 0)
        selected = restore;
    if (object_transform || local_transform) {
        if (object_transform) {
            render_matrix_current_translate(&selected->position);
            render_matrix_current_rotate_euler(&selected->rotation, 1);
            if (selected->extra_transform == 1) {
                render_matrix_current_translate(&selected->extra_position);
                render_matrix_current_rotate_euler(&selected->extra_rotation, 0);
            }
        }
        render_matrix_current_translate(&position);
        render_matrix_current_rotate_euler(&rotation, 0);
        if (local_transform && restore == 0) {
            render_matrix_current_translate(&selected->local_position);
            render_matrix_current_rotate_euler(&selected->local_rotation, 0);
        }
        if (position_out != 0)
            render_matrix_transform_point(0, &actor_node_pose_origin, position_out);
        if (rotation_out != 0)
            matrix_rotation_angles_zyx(0, rotation_out);
    } else {
        if (position_out != 0)
            *position_out = position;
        if (rotation_out != 0)
            *rotation_out = rotation;
    }
    render_matrix_pop();
    return ninja_tree_found_node;
}
#pragma fp_contract reset
