typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Vec3f { f32 x; f32 y; f32 z; } Vec3f;
typedef struct Vec3i { s32 x; s32 y; s32 z; } Vec3i;

typedef struct FldAsterWallTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 field_20;
    void *route_24;
} FldAsterWallTaskTask;

typedef struct FldAsterWallTaskRoute {
    f32 field_00;
    f32 field_04;
    s32 field_08;
    f32 field_0C;
    f32 field_10;
    u8 pad_14[0x08];
    f32 field_1C;
    u8 pad_20[0x08];
    u16 field_28;
    u8 pad_2A[0x02];
    s32 field_2C;
    u8 pad_30[0x08];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u8 pad_44[0xA4];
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
    void *field_1C8;
    u8 pad_1CC[0x20];
    s8 state_1EC;
    u8 pad_1ED[0x73];
    void *field_260;
} FldAsterWallTaskRoute;

typedef struct FldAsterWallTaskGate { s32 value; } FldAsterWallTaskGate;
typedef struct FldAsterWallTaskGlobal {
    u8 pad_00[0x38];
    Vec3f position;
    u8 pad_44[0x174];
    void *field_1B8;
} FldAsterWallTaskGlobal;
typedef struct FldAsterWallTaskResource {
    u8 pad_00[0x24];
    u16 flags;
} FldAsterWallTaskResource;
typedef struct FldAsterWallTaskMotion {
    u8 pad_00[0x1C];
    struct FldAsterWallTaskInner *inner;
} FldAsterWallTaskMotion;
typedef struct FldAsterWallTaskInner {
    s32 state;
    s32 value_04;
    s32 value_08;
} FldAsterWallTaskInner;

extern FldAsterWallTaskGlobal *player_actor;
extern f32 view_near;
extern f32 fog_near;
extern f32 fog_far;
extern const f32 lbl_803495C4;
extern const f64 lbl_803495C8;
extern const f32 lbl_803495D0;
extern const f32 lbl_803495E4;
extern const f32 lbl_80349604;
extern const f32 lbl_80349614;
extern const f32 lbl_80349620;
extern const f32 lbl_8034963C;
extern const f32 lbl_80349640;
extern const f32 lbl_80349644;
extern const f32 lbl_80349648;

extern void grid_cell_centre(const Vec3f *, Vec3f *);
extern void world_cell_centre_position(const Vec3i *, Vec3f *);
extern void grid_cell_steps(const Vec3f *, Vec3i *);
extern void route_task_release(FldAsterWallTaskTask *);
extern void clip_planes_pop(void);
extern void clip_planes_push(void);
extern void scene_light_restore_set(void);
extern void scene_light_save_set(void);
extern void scene_light_set_first_ambient(f32, f32, f32);
extern void route_object_draw_with_textures(FldAsterWallTaskRoute *);
extern void route_object_draw_plain_wrapped(FldAsterWallTaskRoute *);
extern void texture_cache_release_list(void *, s32);
extern void texture_cache_register_list(void *);
extern void view_set_near_far(f32, f32);
extern void material_set_draw_parameters(s32, s32, s32, s32, s32, s32);

/* Route script "fldAsterWall" (lbl_802E2888): keeps the object at its
 * offset inside the player's 2400-unit grid cell, fades field_1C toward
 * -1 near special areas (types 5/7, |y| < 180) and draws it with far
 * plane -1200. */
void fld_aster_wall_task(FldAsterWallTaskTask *task) {
    FldAsterWallTaskRoute *route = (FldAsterWallTaskRoute *)task->route_24;
    Vec3i coords;
    Vec3f point;
    u16 flags;
    s32 value;
    u32 special_type;

    coords.x = route->byte_16A;
    coords.y = 0;
    coords.z = route->byte_16B;
    world_cell_centre_position(&coords, &point);
    if (player_actor != 0) {
        grid_cell_steps(&player_actor->position, &coords);
    } else {
        return;
    }
    if (((FldAsterWallTaskGate *)route->field_260)->value != 0) {
        task->state_19 = 0xFF;
    } else {
        FldAsterWallTaskGlobal *global = player_actor;
        FldAsterWallTaskResource *resource = (FldAsterWallTaskResource *)global->field_1B8;
        flags = resource->flags;
        /* area type from the player record +0x1B8 flags */
        special_type = ((u32)flags & 0x7F00) >> 8;
        /* dead: the player was checked above */
        if (global == 0) {
            return;
        }
        if ((((u32)flags >> 8) & 0xFF) != 0 &&
            (special_type == 5 || special_type == 7) &&
            global->position.y > lbl_8034963C &&
            global->position.y < lbl_80349640) {
            if (route->field_1C > lbl_80349614) {
                route->field_1C -= lbl_80349644;
            }
        } else if (route->field_1C < lbl_803495E4) {
            route->field_1C += lbl_80349644;
        }
    }

    clip_planes_push();
    fog_near = view_near;
    fog_far = lbl_803495D0;
    view_set_near_far(view_near, lbl_803495D0);

    switch (task->state_19) {
    case 0:
        route->state_1EC = 1;
        if (route->resource_100 != 0) {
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
        task->field_20 = lbl_80349648;
        route->flags_176 |= 0x2000;
        task->state_19 = 1;
        break;
    case 1:
        grid_cell_centre(&player_actor->position, &point);
        /* offset + player cell centre - 2400 * wrapped cell steps */
        route->x_38 = route->x_104 + point.x - lbl_803495C4 * (f32)coords.x;
        route->y_3C = route->y_108;
        route->z_40 = route->z_10C + point.z - lbl_803495C4 * (f32)coords.z;
        scene_light_save_set();
        scene_light_set_first_ambient(lbl_80349604, lbl_80349604, lbl_80349604);
        material_set_draw_parameters(6, 128, 0, 6, 128, 1);
        if (((FldAsterWallTaskMotion *)route->field_1C8)->inner->state > 0) {
            value = ((FldAsterWallTaskMotion *)route->field_1C8)->inner->value_04;
        } else {
            value = 0;
        }
        route->field_EC = value;
        if (route->field_E8 == 0) {
            route_object_draw_plain_wrapped(route);
        } else {
            if (((FldAsterWallTaskMotion *)route->field_1C8)->inner->state > 1) {
                value = ((FldAsterWallTaskMotion *)route->field_1C8)->inner->value_08;
            } else {
                value = 0;
            }
            route->field_EC = value;
            route_object_draw_with_textures(route);
        }
        material_set_draw_parameters(4, 0, 0, 7, 0, 1);
        scene_light_restore_set();
        break;
    case 0xFF:
        if (route->state_1EC != 0 && route->resource_100 != 0) {
            texture_cache_release_list(route->resource_100, 0);
        }
        route_task_release(task);
        break;
    }
done:
    clip_planes_pop();
}
