typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f { f32 x; f32 y; f32 z; } Vec3f;
typedef struct Owner { u32 pad0; u32 count; } Owner;
typedef struct Color { u8 red; u8 green; u8 blue; u8 alpha; } Color;
typedef struct RenderState { u32 values[10]; } RenderState;
typedef struct EffectPacket {
    u32 header; Vec3f position; Vec3f direction;
    u32 field_1c; u32 field_20; u32 field_24;
    f32 lower; f32 upper; void *resource; s16 count;
    u16 state_36; u32 state_38;
    Color colors[4]; void *owner;
} EffectPacket;

typedef struct Task {
    char pad0[0x18];
    u8 flags;
    u8 state;
    char pad1a[0xA];
    struct Payload *payload;
} Task;

typedef struct Payload {
    char pad0[8];
    Owner *owner;
    char pad0c[0x10];
    Vec3f position;
    char pad28[0x24];
    struct Resource *resource;
    void *handle;
    s32 value;
} Payload;

typedef struct Callback {
    char pad0[6];
    s16 flags;
} Callback;

typedef struct Resource {
    s16 current;
    char pad2[2];
    void *transform;
    f32 base;
    u8 alpha;
    u8 alpha_step;
    s16 index;
    Callback callback;
    void *handle;
    char pad1c[4];
    u32 flags;
    s16 start;
    s16 end;
    s16 divisor;
    Vec3f position;
    char pad3c[4];
    s16 count;
    char pad3e[2];
    f32 y_velocity;
    f32 base_step;
    f32 y_accel;
    f32 scale;
    f32 variation;
} Resource;

typedef struct Globals {
    char pad0[0x1c4];
    s32 queued;
} Globals;

extern Globals battle_state;
extern const double lbl_80348650;
extern const f32 lbl_8034863C;
extern const f32 lbl_80348644;
extern const f32 lbl_80348678;
extern const f32 lbl_8034868C;
extern void *memset(void *, int, u32);
extern int game_rand(void);
extern void battle_mld_add_reference(int);
extern void battle_mld_file_id_release(int);
extern void battle_command_task_abort_check(Callback *, u8 *);
extern void draw_context_init_default(RenderState *);
extern int draw_context_push(RenderState *);
extern int draw_context_pop(void *);
extern void battle_camera_copy_eye(Vec3f *);
extern void battle_vector_copy(Vec3f *, Vec3f *);
extern void battle_object_local_to_world(Vec3f *, Vec3f *, void *);
extern void vector_z_rotate_by_mode(Vec3f *, s8, f32, f32, f32);
extern void battle_draw_camera_facing_quad(EffectPacket *, s16, void *, int);
extern void arena_free_list0_clone(void *);

static inline int EffectType(u32 flags) {
    if(flags & 0x80) return 1;
    if(flags & 0x40) return 2;
    if(flags & 0x10) return 3;
    return 0;
}
void battle_rising_sprite_ring_task(Task *task) {
    Payload *payload = task->payload;
    Resource *resource = payload->resource;
    int mode;

    switch (task->state) {
    case 0:
        battle_mld_add_reference((int)resource->handle);
        task->state = 1;
        task->payload->handle = resource->handle;
        task->payload->value = -1;
        /* fall through */
    case 1:
        if (resource->current < resource->start) {
            break;
        }
        task->state = 2;
        resource->alpha = 0xff;
        resource->alpha_step = (u8)(0xff / resource->divisor);
        break;
    case 2:
        task->state = 3;
        {
            f32 random = lbl_8034863C * (f32)game_rand();
            resource->index = (s16)((f32)(payload->owner->count - 1) * random);
        }
        break;
    case 3: {
        RenderState state;
        EffectPacket packet;
        Vec3f random;
        Vec3f base;
        s16 i;

        if (resource->end >= 0 && resource->current >= resource->end) {
            task->state = 0xfa;
            break;
        }
        if (resource->current >= resource->end - resource->divisor) {
            if (resource->alpha >= resource->alpha_step) {
                resource->alpha -= resource->alpha_step;
            } else {
                resource->alpha = 0;
                task->state = 0xfa;
            }
        }

        draw_context_init_default(&state);
        if ((resource->flags & 0x20000000) != 0) {
            state.values[7] = 8;
            state.values[8] = 10;
        }
        mode = EffectType(resource->flags);
        if (draw_context_push(&state) != 0) {
            memset(&packet, 0, sizeof(packet));
            packet.state_38 = 0;
            packet.lower = resource->scale;
            packet.upper = resource->scale;
            packet.owner = payload->owner;
            packet.count = resource->index;
            battle_camera_copy_eye(&packet.direction);
            packet.colors[0].red = 0xff;
            packet.colors[0].green = 0xff;
            packet.colors[0].blue = 0xff;
            packet.colors[0].alpha = 0xff;
            packet.colors[0].red = resource->alpha;
            packet.colors[1].red = 0xff;
            packet.colors[1].green = 0xff;
            packet.colors[1].blue = 0xff;
            packet.colors[1].alpha = 0xff;
            packet.colors[1].red = resource->alpha;
            packet.colors[2].red = 0xff;
            packet.colors[2].green = 0xff;
            packet.colors[2].blue = 0xff;
            packet.colors[2].alpha = 0xff;
            packet.colors[2].red = resource->alpha;
            packet.colors[3].red = 0xff;
            packet.colors[3].green = 0xff;
            packet.colors[3].blue = 0xff;
            packet.colors[3].alpha = 0xff;
            packet.colors[3].red = resource->alpha;
            resource->index++;
            if (resource->index >= payload->owner->count) {
                resource->index = 0;
            }
            switch(resource->flags & 0xf) {
            case 1:
                battle_vector_copy(&resource->position, &base);
                break;
            default:
                battle_object_local_to_world(&resource->position, &base, resource->transform);
                break;
            }
            for (i = 0; i < resource->count; i++) {
                vector_z_rotate_by_mode(&random, 0, lbl_8034868C,
                             resource->base +
                                 (f32)i * (lbl_80348644 / (f32)resource->count),
                             resource->variation);
                payload->position.x = random.x + base.x;
                payload->position.y = random.y + base.y;
                payload->position.z = random.z + base.z;
                battle_vector_copy(&payload->position, &packet.position);
                battle_draw_camera_facing_quad(&packet, 0, 0, mode);
            }
            resource->position.y += resource->y_velocity;
            resource->y_velocity += resource->y_accel;
            draw_context_pop(0);
        }
        resource->base += resource->base_step;
        break;
    }
    case 0xf9:
    case 0xfa:
        battle_mld_file_id_release((int)resource->handle);
        arena_free_list0_clone(resource);
        task->flags |= 0x40;
        battle_state.queued--;
        return;
    default:
        break;
    }

    resource->current++;
    battle_command_task_abort_check(&resource->callback, &task->state);
}
