typedef signed short s16;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f { f32 x; f32 y; f32 z; } Vec3f;
typedef struct Vec3i { s32 x; s32 y; s32 z; } Vec3i;

typedef struct FldStorm1WallTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 field_20;
    void *route_24;
} FldStorm1WallTaskTask;

typedef struct FldStorm1WallTaskMotion {
    u8 pad_00[0x10];
    void *init_object;
    u8 pad_14[0x08];
    struct FldStorm1WallTaskInner *inner;
} FldStorm1WallTaskMotion;
typedef struct FldStorm1WallTaskInner {
    s32 state;
    s32 value_04;
    s32 value_08;
} FldStorm1WallTaskInner;

typedef struct FldStorm1WallTaskRoute {
    u8 pad_00[0x08];
    s32 field_08;
    f32 field_0C;
    f32 field_10;
    u8 pad_14[0x18];
    s32 field_2C;
    u8 pad_30[0x08];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[0xA0];
    void *field_E4;
    void *field_E8;
    s32 field_EC;
    u8 pad_F0[0x10];
    void *resource_100;
    f32 x_104;
    f32 y_108;
    f32 z_10C;
    u8 pad_110[0x5A];
    u8 byte_16A;
    u8 byte_16B;
    u8 pad_16C[0x0A];
    u16 flags_176;
    u8 pad_178[0x50];
    FldStorm1WallTaskMotion *motion_1C8;
    u8 pad_1CC[0x20];
    s8 state_1EC;
    u8 pad_1ED[0x73];
    void *gate_260;
} FldStorm1WallTaskRoute;

typedef struct FldStorm1WallTaskGlobal {
    u8 pad_00[0x38];
    Vec3f position;
} FldStorm1WallTaskGlobal;

extern FldStorm1WallTaskGlobal *player_actor;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const f32 lbl_803495C4;
extern const f64 lbl_803495C8;
extern const f32 lbl_803495D0;
extern const f32 lbl_80349620;
extern const f32 lbl_80349604;
extern const f32 lbl_8034964C;
extern const f32 lbl_80349650;

extern u16 world_ambience_frame_count;
extern void texcoord_scroll_tree(void *, s32, s32);
extern void grid_cell_centre(const Vec3f *, Vec3f *);
extern void world_cell_centre_position(const Vec3i *, Vec3f *);
extern void grid_cell_steps(const Vec3f *, Vec3i *);
extern void route_task_release(FldStorm1WallTaskTask *);
extern void clip_planes_pop(void);
extern void clip_planes_push(void);
extern int render_flags_read_word(void);
extern void render_flags_set_word(int);
extern void scene_light_restore_set(void);
extern void scene_light_save_set(void);
extern void scene_light_set_first_ambient(f32, f32, f32);
extern void route_object_draw_with_textures(FldStorm1WallTaskRoute *);
extern void route_object_draw_plain_wrapped(FldStorm1WallTaskRoute *);
extern void texcoord_translate_tree(void *, s32, s32, s32);
extern void texture_cache_release_list(void *, s32);
extern void texture_cache_register_list(void *);
extern void view_set_near_far(f32, f32);

/* Route script "fldStorm1" (lbl_802E2888): the grid-following sibling of
 * fld_aster_wall_task without the fade; re-anchors once when field_20 is -300,
 * then every frame after drawing. */
void fld_storm1_wall_task(FldStorm1WallTaskTask *task) {
    FldStorm1WallTaskRoute *route = (FldStorm1WallTaskRoute *)task->route_24;
    Vec3i coords;
    Vec3f point;
    s32 value;

    coords.x = route->byte_16A;
    coords.y = 0;
    coords.z = route->byte_16B;
    world_cell_centre_position(&coords, &point);
    if (player_actor != 0) {
        grid_cell_steps(&player_actor->position, &coords);
    } else {
        return;
    }

    if (*(s32 *)route->gate_260 != 0) {
        task->state_19 = 0xFF;
    } else if (player_actor == 0) {
        return;
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_803495D0;
    view_set_near_far(view_near, lbl_803495D0);

    switch (task->state_19) {
    case 0:
        route->state_1EC = 1;
        if (route->resource_100 != 0) {
            route->state_1EC = 1;
            texture_cache_register_list(route->resource_100);
        }
        route->field_0C = lbl_80349620;
        route->field_10 = lbl_803495D0;
        route->field_08 = 1;
        route->field_2C = 1;
        route->flags_176 = 0;
        route->x_38 -= point.x;
        route->z_40 -= point.z;
        route->x_104 = route->x_38;
        route->y_108 = route->y_3C;
        route->z_10C = route->z_40;
        texcoord_translate_tree(route->field_E4, (s16)(world_ambience_frame_count * 3), 0, 0);
        route->flags_176 = 0x2001;
        *(s32 *)((u8 *)route->motion_1C8->init_object + 0x14) |= 1;
        route->field_2C = 0;
        task->field_20 = lbl_8034964C;
        task->state_19 = 1;
        break;
    case 1:
        /* one-shot re-anchor (-300 -> -255) */
        if (lbl_8034964C == task->field_20) {
            grid_cell_centre(&player_actor->position, &point);
            route->x_38 = route->x_104 + point.x -
                          lbl_803495C4 * (f32)coords.x;
            route->y_3C = route->y_108;
            route->z_40 = route->z_10C + point.z - lbl_803495C4 * (f32)coords.z;
            task->field_20 = lbl_80349650;
        }
        scene_light_save_set();
        scene_light_set_first_ambient(lbl_80349604, lbl_80349604, lbl_80349604);
        texcoord_translate_tree(route->field_E4, 3, 0, 0);
        if (route->motion_1C8->inner->state > 0) {
            value = route->motion_1C8->inner->value_04;
        } else {
            value = 0;
        }
        route->field_EC = value;
        if (route->field_E8 == 0) {
            {
                int handle = render_flags_read_word();
                /* temporarily set bits 0x00405000 */
                render_flags_set_word(handle | 0x00405000);
                route_object_draw_plain_wrapped(route);
                render_flags_set_word(handle);
            }
        } else {
            if (route->motion_1C8->inner->state > 1) {
                value = route->motion_1C8->inner->value_08;
            } else {
                value = 0;
            }
            route->field_EC = value;
            route_object_draw_with_textures(route);
        }
        grid_cell_centre(&player_actor->position, &point);
        route->x_38 = route->x_104 + point.x -
                      lbl_803495C4 * (f32)coords.x;
        route->y_3C = route->y_108;
        route->z_40 = route->z_10C + point.z - lbl_803495C4 * (f32)coords.z;
        scene_light_restore_set();
        break;
    case 0xFF:
        if (route->state_1EC != 0 && route->resource_100 != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        break;
    }
    clip_planes_pop();
}
