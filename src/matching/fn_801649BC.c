typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Rot3 {
    s32 x, y, z;
} Rot3;

typedef struct ScriptCmdAnimateVolumesResource {
    u32 unknown_00;
    u32 value_04;
} ScriptCmdAnimateVolumesResource;

typedef struct ScriptCmdAnimateVolumesTarget {
    unsigned char pad_00[0x18];
    Vec3 *position_18;
    unsigned char pad_1C[4];
    Rot3 *rotation_20;
} ScriptCmdAnimateVolumesTarget;

typedef struct ScriptCmdAnimateVolumesOwner {
    unsigned char pad_00[0x38];
    Vec3 position_38;
    Rot3 rotation_44;
    Vec3 scale_50;
    unsigned char pad_5C[0x8C];
    ScriptCmdAnimateVolumesResource *resource_e8;
    void *value_ec;
    void *value_f0;
    void *value_f4;
    unsigned char pad_f8[0x70];
    s16 state_168;
    s16 pad_16a;
    u16 value_16c;
    u16 value_16e;
    u16 value_170;
    u16 pad_172;
    unsigned char pad_174[0x18];
    f32 value_18c;
    f32 value_190;
    u32 value_194;
    u32 value_198;
    u32 value_19c;
    f32 value_1a0;
    unsigned char pad_1A4[0x18];
    ScriptCmdAnimateVolumesTarget *target_1bc;
    unsigned char pad_1C0[0x4C];
    Rot3 rotation_20c;
    unsigned char pad_218[0x34];
    Vec3 position_24c;
} ScriptCmdAnimateVolumesOwner;

typedef struct ScriptCmdAnimateVolumesRoot {
    unsigned char pad_00[0x1D8];
    struct {
        unsigned char pad_00[8];
        ScriptCmdAnimateVolumesOwner *owner_08;
    } *child_1D8;
} ScriptCmdAnimateVolumesRoot;

typedef struct ScriptCmdAnimateVolumesEvent {
    unsigned char pad_00[0x1C];
    u32 value_1C;
    u32 value_20;
    f32 value_24;
} ScriptCmdAnimateVolumesEvent;

extern const Vec3 script_picture_render_base;
__declspec(section ".sdata2") extern const f32 lbl_8034AA80;
__declspec(section ".sdata2") extern const f32 lbl_8034AA88;
__declspec(section ".sdata2") extern const f32 lbl_8034AA98;
__declspec(section ".sdata2") extern const f32 lbl_8034AAAC;
extern double __fabs(double value);
extern s32 actor_route_animation(u16, ScriptCmdAnimateVolumesOwner *, f32);
extern void *route_chain_list_word(ScriptCmdAnimateVolumesOwner *, s32);
extern u32 motion_sample_first_node(void *, Vec3 *, Rot3 *, Vec3 *, f32);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, Vec3 *input, Vec3 *output);
extern void matrix_rotation_angles_yxz(void *matrix, Rot3 *rotation);
extern void render_matrix_pop(void);
extern void collision_list_update_world(void *resource);

static inline void fn_801649BC_render(ScriptCmdAnimateVolumesOwner *owner, u16 flags, Vec3 *position,
                                      Rot3 *rotation)
{
    Vec3 base;
    f32 saved_z;
    f32 saved_y;
    f32 saved_x;
    s32 saved_rz;
    s32 saved_ry;
    s32 saved_rx;

    saved_x = owner->position_38.x;
    saved_y = owner->position_38.y;
    saved_z = owner->position_38.z;
    saved_rx = owner->rotation_44.x;
    saved_ry = owner->rotation_44.y;
    saved_rz = owner->rotation_44.z;
    base = script_picture_render_base;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    position->x = position->x * owner->scale_50.x;
    position->y = position->y * owner->scale_50.y;
    position->z = position->z * owner->scale_50.z;
    render_matrix_translate(0, owner->position_24c.x, owner->position_24c.y, owner->position_24c.z);
    render_matrix_rotate_zyx(0, owner->rotation_20c.x, owner->rotation_20c.y, owner->rotation_20c.z);
    if (flags & 1) {
        render_matrix_translate(0, position->x, position->y, position->z);
    }
    if (flags & 2) {
        render_matrix_rotate_zyx(0, rotation->x, rotation->y, rotation->z);
    }
    render_matrix_transform_point(0, &base, position);
    matrix_rotation_angles_yxz(0, rotation);
    owner->target_1bc->position_18->x = position->x;
    owner->target_1bc->position_18->y = position->y;
    owner->target_1bc->position_18->z = position->z;
    owner->target_1bc->rotation_20->x = rotation->x;
    owner->target_1bc->rotation_20->y = rotation->y;
    owner->target_1bc->rotation_20->z = rotation->z;
    render_matrix_pop();
    collision_list_update_world(owner->target_1bc);
    owner->position_38.x = saved_x;
    owner->position_38.y = saved_y;
    owner->position_38.z = saved_z;
    owner->rotation_44.x = saved_rx;
    owner->rotation_44.y = saved_ry;
    owner->rotation_44.z = saved_rz;
}

s32 script_cmd_animate_volumes(ScriptCmdAnimateVolumesRoot *root, ScriptCmdAnimateVolumesEvent *event) {
    ScriptCmdAnimateVolumesOwner *owner = root->child_1D8->owner_08;

    switch (owner->state_168) {
    case 0: {
        u32 id = event->value_1C;
        f32 scale;

        owner->value_170 = id;
        owner->position_24c.x = owner->position_38.x;
        owner->position_24c.y = owner->position_38.y;
        owner->position_24c.z = owner->position_38.z;
        owner->rotation_20c.x = owner->rotation_44.x;
        owner->rotation_20c.y = owner->rotation_44.y;
        owner->rotation_20c.z = owner->rotation_44.z;
        scale = event->value_24;
        if (lbl_8034AA98 == scale) {
            scale = lbl_8034AA88;
        }
        if (lbl_8034AA80 == scale) {
            return 0;
        }
        scale = lbl_8034AA88 / scale;

        if (id == 0xFFFFFFFF) {
            owner->value_f0 = owner->resource_e8;
            owner->value_1a0 = owner->value_18c;
            owner->resource_e8 = 0;
            owner->value_18c = lbl_8034AA80;
            owner->value_190 = lbl_8034AA80;
            owner->value_19c = 1;
            owner->value_198 = 1;
            return 0;
        }
        if (actor_route_animation(owner->value_170, owner, scale) == 0) {
            return 0;
        }

        if (event->value_20 == 0x7FFFFFFF) {
            owner->value_f4 = owner->value_ec;
            owner->value_ec = 0;
        } else {
            void *value = route_chain_list_word(owner, event->value_20);
            if (value != owner->value_ec) {
                owner->value_f4 = owner->value_ec;
                owner->value_ec = value;
            }
        }
        owner->state_168 = 1;
        /* fall through */
    }
    case 1: {
        s32 id = event->value_1C;
        Vec3 position;
        Vec3 extra;
        Rot3 rotation;
        u32 result;

        if (id == 0x7FFFFFFF) {
            owner->value_18c = lbl_8034AA80;
        } else if (id == 0x7FFFFFFE) {
            owner->value_18c = (f32)owner->resource_e8->value_04 - lbl_8034AA88;
        }

        result = motion_sample_first_node(owner->resource_e8, &position, &rotation, &extra, owner->value_18c);
        if (owner->target_1bc != 0) {
            fn_801649BC_render(owner, result, &position, &rotation);
        }

        if (lbl_8034AA80 < owner->value_190) {
            if (owner->value_18c >=
                (f32)owner->resource_e8->value_04 - lbl_8034AAAC) {
                owner->value_190 = lbl_8034AA80;
                owner->value_18c =
                    (f32)owner->resource_e8->value_04 - lbl_8034AA88;
                return 0;
            }
            if (owner->value_18c + owner->value_190 >
                (f32)owner->resource_e8->value_04 - lbl_8034AA88) {
                event->value_1C = 0x7FFFFFFE;
            }
        } else {
            if (owner->value_18c < (f32)__fabs((double)owner->value_190)) {
                if (lbl_8034AA80 != owner->value_18c) {
                    event->value_1C = 0x7FFFFFFF;
                } else {
                    owner->value_190 = lbl_8034AA80;
                    owner->value_18c = lbl_8034AA80;
                    return 0;
                }
            } else if (owner->value_18c + owner->value_190 < lbl_8034AA80) {
                event->value_1C = 0x7FFFFFFF;
            }
        }
        break;
    }
    default:
        break;
    }

    return 1;
}
