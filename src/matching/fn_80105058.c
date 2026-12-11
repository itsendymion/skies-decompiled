typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct RisingParticleTaskRoute RisingParticleTaskRoute;
typedef struct RisingParticleTaskOwnerRoute RisingParticleTaskOwnerRoute;
typedef struct RisingParticleTaskOwner RisingParticleTaskOwner;
typedef struct RisingParticleTaskTask RisingParticleTaskTask;

typedef struct RisingParticleTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} RisingParticleTaskVec3;

struct RisingParticleTaskRoute {
    u8 pad_00[0x1C];
    f32 value_1C;
    u8 pad_20[0x18];
    RisingParticleTaskVec3 position_38;
    u8 pad_44[0xBC];
    void *resource_100;
    u8 pad_104[0x108];
    s32 slot_20C;
};

struct RisingParticleTaskOwnerRoute {
    u8 pad_00[0x25C];
    u32 *slots_25C;
};

struct RisingParticleTaskOwner {
    u8 pad_00[0x24];
    RisingParticleTaskOwnerRoute *route_24;
};

struct RisingParticleTaskTask {
    u8 pad_00[0x08];
    RisingParticleTaskOwner *owner_08;
    u8 pad_0C[0x0D];
    u8 state_19;
    u8 pad_1A[0x06];
    f32 value_20;
    RisingParticleTaskRoute *route_24;
};

extern const f32 lbl_80349B7C;
extern const f32 lbl_80349B80;

extern void rising_particle_start(RisingParticleTaskRoute *route);
extern void rising_particle_move_draw(RisingParticleTaskRoute *route, RisingParticleTaskOwner *owner);
extern void render_matrix_transform_point(s32 mode, RisingParticleTaskVec3 *input,
                        RisingParticleTaskVec3 *output);
extern s32 route_record100_active(RisingParticleTaskRoute *route);
extern void texture_cache_release_list(void *resource, s32 value);
extern void route_task_release(RisingParticleTaskTask *task);

void rising_particle_task(RisingParticleTaskTask *task) {
    RisingParticleTaskRoute *route;
    RisingParticleTaskOwnerRoute *owner_route;
    u32 *slots;
    s32 state;
    f32 height_base;

    if (task == 0) {
        return;
    }

    route = task->route_24;
    if (route == 0) {
        return;
    }

    state = task->state_19;
    if (state == 4) {
        goto state_4;
    }
    if (state < 4) {
        if (state == 1) {
            goto done;
        }
        if (state >= 1) {
            goto state_2_dispatch;
        }
        if (state >= 0) {
            goto state_0;
        }
        goto done;

state_2_dispatch:
        if (state >= 3) {
            goto done;
        }
        goto state_2;
    } else {
        if (state == 0xFF) {
            goto state_4;
        }
        if (state >= 0xFF) {
            return;
        }
        return;
    }

state_0:
    rising_particle_start(route);
    task->state_19 = 2;
    goto done;

state_2:
    {
        RisingParticleTaskVec3 output;
        f32 height;

        rising_particle_move_draw(route, task->owner_08);
        render_matrix_transform_point(0, &route->position_38, &output);
        height = output.z;
        height_base = lbl_80349B7C;
        task->value_20 = height_base + height;
        if (route->value_1C <= lbl_80349B80) {
            route->value_1C = lbl_80349B80;
            task->state_19 = 4;
        }
    }
    goto done;

state_4:
    if (route_record100_active(route) != 0) {
        texture_cache_release_list(route->resource_100, 0);
    }

    if (task->owner_08 != 0) {
        owner_route = task->owner_08->route_24;
        if (owner_route != 0) {
            slots = owner_route->slots_25C;
            if (slots != 0 && route->slot_20C >= 0) {
                slots[route->slot_20C] = 0;
            }
        }
    }

    route_task_release(task);

done:
    ;
}
