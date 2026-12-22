typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct AttachedActorPoseVec3f {
    f32 x, y, z;
} AttachedActorPoseVec3f;

typedef struct AttachedActorPoseVec3i {
    s32 x, y, z;
} AttachedActorPoseVec3i;

typedef struct AttachedActorPoseResource {
    u8 pad_00[0x18];
    u8 flags;
    u8 kind;
    u8 pad_1A[0xA];
    struct AttachedActorPoseObject *active;
} AttachedActorPoseResource;

typedef struct AttachedActorPoseObject AttachedActorPoseObject;

typedef struct AttachedActorPoseLink {
    void *field_00;
    AttachedActorPoseResource *resource;
    AttachedActorPoseObject *object;
} AttachedActorPoseLink;

typedef struct AttachedActorPoseName {
    u8 pad_00[0x24];
    char name[1];
} AttachedActorPoseName;

struct AttachedActorPoseObject {
    u8 pad_000[0x38];
    AttachedActorPoseVec3f position;
    AttachedActorPoseVec3i rotation;
    u8 pad_050[0x64];
    AttachedActorPoseVec3f position_2;
    AttachedActorPoseVec3i rotation_2;
    u8 pad_0CC[0x1C];
    u32 cache_word;
    u8 pad_0EC[0x18];
    AttachedActorPoseVec3f state_position;
    AttachedActorPoseVec3i state_rotation;
    u8 pad_11C[0x50];
    s16 enabled;
    u8 pad_16E[0x1E];
    f32 cache_float;
    u8 pad_190[0x38];
    AttachedActorPoseName *name_resource;
    u8 pad_1CC[0x0C];
    AttachedActorPoseLink *link;
};

typedef struct AttachedActorPoseChild {
    u8 pad_000[4];
    AttachedActorPoseResource *status;
    AttachedActorPoseObject *destination;
    u8 pad_00C[0x16C];
    s32 state;
    u32 resource_and_class;
    u32 mode;
    AttachedActorPoseVec3f position;
    AttachedActorPoseVec3i rotation;
} AttachedActorPoseChild;

typedef struct AttachedActorPoseRoot {
    u8 pad_000[0x1D8];
    AttachedActorPoseChild *child;
    s32 field_1dc;
    u8 pad_1E0[0x8C];
    u8 mode_26c;
} AttachedActorPoseRoot;

typedef struct AttachedActorPoseCache {
    AttachedActorPoseResource *resource;
    AttachedActorPoseObject *object;
    u32 resource_id;
    u32 mode;
    AttachedActorPoseVec3f position;
    AttachedActorPoseVec3i rotation;
    f32 object_float;
    u32 object_word;
} AttachedActorPoseCache;

extern AttachedActorPoseCache actor_pose_cache;
extern s32 actor_pose_cache_users;
extern u32 actor_model_class;
extern AttachedActorPoseObject *player_actor;
extern s32 party_route[];
extern const char actor_pose_constants[];
extern const f32 lbl_80348D70;
__declspec(section ".sdata2") extern const char special_model_name_a[];
__declspec(section ".sdata2") extern const char special_model_name_b[];
__declspec(section ".sdata2") extern const char special_model_name_c[];
__declspec(section ".sdata2") extern const char class6_model_name[];

extern AttachedActorPoseResource *field_index_spawned_object(u32 resource_id);
extern s32 actor_has_script_target(AttachedActorPoseRoot *root);
extern s32 fn_8025EF88(const char *name, const char *resource);
extern void actor_node_pose_sample(AttachedActorPoseObject *object, u32 mode,
                        AttachedActorPoseVec3f *position,
                        AttachedActorPoseVec3i *rotation);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 matrix);
extern void render_matrix_current_translate(void *value);
extern void render_matrix_current_rotate_euler(void *value, s32 repeat_z);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_transform_point(s32 matrix, const void *input, void *output);
extern void render_matrix_pop(void);
extern void matrix_rotation_angles_yxz(s32 matrix, void *output);

/* Same body as actor_pose_cache_clear (pose cache reset), expanded inline here. */
static inline void ClearCache(void)
{
    AttachedActorPoseCache *cache = &actor_pose_cache;
    int zero = 0;
    float fzero = lbl_80348D70;

    cache->resource = (AttachedActorPoseResource *)zero;
    cache->object = (AttachedActorPoseObject *)zero;
    cache->mode = zero;
    cache->resource_id = zero;
    cache->position.z = fzero;
    cache->position.y = fzero;
    cache->position.x = fzero;
    cache->rotation.z = zero;
    cache->rotation.y = zero;
    cache->rotation.x = zero;
    cache->object_word = zero;
    cache->object_float = fzero;
    actor_pose_cache_users = zero;
}

/* party_route[1] is the current scene id; 500..599 are battle scenes. */
static inline s32 InBattleScene(void)
{
    s32 scene = 0;

    if (party_route[1] >= 500 && party_route[1] < 600) {
        scene = 1;
    }
    scene = scene != 0;
    return scene;
}

static inline s32 IsSpecialScene(void)
{
    s32 special = 0;

    if (party_route[1] == 107 || party_route[1] == 209) {
        special = 1;
    }
    special = special != 0;
    return special;
}

static inline void Classify(AttachedActorPoseObject *object, const char *table)
{
    const char *name = object->name_resource->name;

    if (InBattleScene() == 0) {
        if (fn_8025EF88(table + 0x100, name) == 0) {
            actor_model_class = 3;
        } else if (fn_8025EF88(table + 0x110, name) == 0) {
            actor_model_class = 4;
        } else if (fn_8025EF88(table + 0x120, name) == 0) {
            actor_model_class = 2;
        } else if (IsSpecialScene()) {
            if (fn_8025EF88(special_model_name_a, name) == 0 ||
                fn_8025EF88(special_model_name_b, name) == 0 ||
                fn_8025EF88(table + 0x130, name) == 0) {
                actor_model_class = 1;
            } else {
                actor_model_class = 0;
            }
        } else if (fn_8025EF88(table + 0x13C, name) == 0) {
            actor_model_class = 1;
        } else if (fn_8025EF88(special_model_name_c, name) == 0) {
            actor_model_class = 5;
        } else {
            actor_model_class = 0;
        }
    } else if (fn_8025EF88(class6_model_name, name) == 0 ||
               fn_8025EF88(table + 0x148, name) == 0) {
        actor_model_class = 6;
    } else if (fn_8025EF88(table + 0x100, name) == 0) {
        actor_model_class = 3;
    } else if (fn_8025EF88(table + 0x110, name) == 0) {
        actor_model_class = 4;
    } else {
        actor_model_class = 0;
    }
}

static inline void ClassifyChild(AttachedActorPoseChild *child,
                                 AttachedActorPoseObject *object, const char *table)
{
    Classify(object, table);
    child->resource_and_class = (u16)child->resource_and_class;
    child->resource_and_class |= actor_model_class << 16;
}

static inline s32 GetStatus(AttachedActorPoseRoot *root, AttachedActorPoseChild *child)
{
    if (root != 0 && child != 0 && child->status != 0) {
        switch (child->status->kind) {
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

void attached_actor_pose(AttachedActorPoseRoot *root)
{
    const char *table = actor_pose_constants;
    AttachedActorPoseVec3f position;
    AttachedActorPoseVec3f saved_position;
    AttachedActorPoseVec3i rotation;
    AttachedActorPoseVec3i saved_rotation;
    AttachedActorPoseCache *cache;
    AttachedActorPoseChild *child;
    AttachedActorPoseObject *object;
    AttachedActorPoseObject *destination;
    AttachedActorPoseResource *resource;
    u16 id;
    s32 cached = 0;

    if (actor_pose_cache_users < 0) {
        ClearCache();
        return;
    }

    if (actor_pose_cache.resource != 0 &&
        (actor_pose_cache.resource->flags & 0x40) != 0) {
        ClearCache();
        return;
    }

    if (root == 0) {
        return;
    }
    child = root->child;
    if (child == 0) {
        return;
    }
    if (child->state == 0) {
        return;
    }

    if (root->mode_26c == 1) {
        if (GetStatus(root, child) == 0 && child->state == 3) {
            return;
        }
    }

    cache = &actor_pose_cache;
    /* Cache hit needs the same resource id, a resolved object and a live
     * update count; otherwise resolve the object again. */
    if (cache->resource_id != (id = child->resource_and_class) ||
        cache->object == 0 || actor_pose_cache_users <= 0) {
        if (id == 0xFFFF) {
            object = player_actor;
            if (object != 0) {
                if (object->link != 0) {
                    actor_pose_cache.resource = object->link->resource;
                }
            } else {
                return;
            }
        } else {
            resource = field_index_spawned_object(id);
            if (resource != 0) {
                actor_pose_cache.resource = resource;
                object = resource->active;
            } else {
                return;
            }
        }
        cache->resource_id = (u16)child->resource_and_class;
        actor_pose_cache.object = object;
    } else {
        cached = 1;
        object = cache->object;
    }

    if (child->state == 1) {
        actor_pose_cache_users++;
        ClassifyChild(child, object, table);
        child->state = 3;
    } else {
        actor_model_class = child->resource_and_class >> 16;
        if (actor_model_class == 0xFFFF) {
            Classify(object, table);
            child->resource_and_class = (u16)child->resource_and_class;
            child->resource_and_class |= actor_model_class << 16;
        }
    }

    if (actor_has_script_target(root) != 0) {
        destination = child->destination;
    } else {
        destination = (AttachedActorPoseObject *)root;
    }

    destination->position_2 = child->position;
    destination->rotation_2 = child->rotation;

    if (object->link != 0 && object->link->object != 0) {
        object = object->link->object;
    }

    position.z = lbl_80348D70;
    position.y = lbl_80348D70;
    position.x = lbl_80348D70;
    rotation.z = 0;
    rotation.y = 0;
    rotation.x = 0;

    child = root->child;
    if (child->state == 2) {
        saved_position = object->state_position;
        saved_rotation = object->state_rotation;
        object->state_position = destination->position_2;
        object->state_rotation = destination->rotation_2;
        actor_node_pose_sample(object, child->mode | 0x40000000, &position, &rotation);
        object->state_position = saved_position;
        object->state_rotation = saved_rotation;
        if (root->field_1dc == 0) {
            actor_pose_cache_users--;
        }
    } else if (cached != 0) {
        cache = &actor_pose_cache;
        if (cache->mode == child->mode &&
            cache->object_word == object->cache_word &&
            cache->object_float == object->cache_float &&
            actor_model_class != 3) {
            position = cache->position;
            rotation = cache->rotation;
        } else {
            actor_node_pose_sample(object, child->mode, &position, &rotation);
            actor_pose_cache.position = position;
            actor_pose_cache.rotation = rotation;
            cache->mode = child->mode;
            actor_pose_cache.object_word = object->cache_word;
            actor_pose_cache.object_float = object->cache_float;
        }
    } else {
        if (actor_model_class != 6) {
            actor_node_pose_sample(object, child->mode, &position, &rotation);
        }
        actor_pose_cache.position = position;
        actor_pose_cache.rotation = rotation;
        actor_pose_cache.mode = child->mode;
        actor_pose_cache.object_word = object->cache_word;
        actor_pose_cache.object_float = object->cache_float;
    }

    if (actor_model_class == 6) {
        destination->position = object->position;
        destination->rotation = object->rotation;
        return;
    }

    if (object->enabled == 0 && actor_model_class != 5 &&
        position.x == lbl_80348D70 && position.y == lbl_80348D70 &&
        position.z == lbl_80348D70 && rotation.x == 0 && rotation.y == 0 &&
        rotation.z == 0) {
        destination->position = object->position;
        destination->rotation = object->rotation;
        return;
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_current_translate(&object->position);
    render_matrix_current_rotate_euler(&object->rotation, 1);
    if (actor_model_class == 5) {
        render_matrix_translate(0, lbl_80348D70, object->position_2.y, lbl_80348D70);
    } else if (object->enabled != 0) {
        render_matrix_current_translate(&object->position_2);
        render_matrix_current_rotate_euler(&object->rotation_2, 0);
    }
    render_matrix_current_translate(&position);
    render_matrix_transform_point(0, table + 0x88, &destination->position);
    render_matrix_pop();
    render_matrix_current_rotate_euler(&object->rotation, 1);
    if (object->enabled != 0) {
        render_matrix_current_rotate_euler(&object->rotation_2, 0);
    }
    render_matrix_current_rotate_euler(&rotation, 0);
    matrix_rotation_angles_yxz(0, &destination->rotation);
    render_matrix_pop();
}
