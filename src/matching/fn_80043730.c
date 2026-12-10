typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f { f32 x; f32 y; f32 z; } Vec3f;
typedef struct Color { u8 red; u8 green; u8 blue; u8 alpha; } Color;
typedef struct RenderState { u32 values[10]; } RenderState;
typedef struct EffectPacket {
    u32 header; Vec3f position; Vec3f direction;
    u32 field_1c; u32 field_20; u32 field_24;
    f32 lower; f32 upper; void *resource; s16 count;
    u16 state_36; u32 state_38;
    Color colors[4]; void *owner;
} EffectPacket;

typedef struct Callback {
    char pad0[6];
    s16 flags;
} Callback;

typedef struct Particle {
    s16 current;
    s16 start;
    s16 end;
    char pad6[2];
    Vec3f position8;
    Vec3f base14;
    Vec3f velocity20;
    f32 step2C;
    f32 scale30;
    f32 size34;
    void *owner38;
    s16 index3C;
    char pad3E[2];
    u32 flags40;
    u32 flags44;
    u8 alpha48;
    u8 alphaStep49;
    s16 bounce4A;
    s16 bounceLimit4C;
    char pad4E[6];
    f32 effect54;
    struct Object *object58;
    char pad5C[0x178];
    s16 first1D4;
    s16 last1D6;
    s16 tick1D8;
    char pad1DA[2];
    s32 resource1DC;
    Callback callback1E0;
} Particle;

typedef struct Payload {
    char pad0[8];
    void *resource8;
    char padC[0x14];
    Vec3f vector20;
    char pad2C[0x20];
    Particle *particle;
    void *handle;
    s32 value;
} Payload;

typedef struct Task {
    char pad0[0x18];
    u8 flags;
    u8 state;
    char pad1A[0xA];
    Payload *payload;
} Task;

typedef struct Object {
    char pad0[0x18];
    Vec3f position18;
} Object;

typedef struct Globals {
    char pad0[0x1c4];
    s32 queued;
} Globals;

extern Globals battle_state;
extern const f32 lbl_80348638;
extern const f32 lbl_80348648;
extern const f32 lbl_80348680;
extern const f32 lbl_80348688;
extern void *memset(void *, int, u32);
extern void battle_mld_add_reference(int);
extern void battle_mld_file_id_release(int);
extern void battle_vector_copy(Vec3f *, Vec3f *);
extern int float_store_zero_return_one(Vec3f *vector, f32 x, f32 z);
extern s16 battle_effect_keyframe_value(s16 tick, s16 *table, s16 first, s16 last);
extern void render_texture_select_list(void *resource);
extern void draw_context_init_default(RenderState *);
extern int draw_context_push(RenderState *);
extern int draw_context_pop(int);
extern void battle_draw_record_init_constants(u32 *);
extern void battle_camera_copy_eye(Vec3f *);
extern void battle_draw_camera_facing_quad(EffectPacket *, s16, void *, int);
extern void battle_particle_spawn_trailing_copy(Particle *, s16);
extern void battle_fragments_draw(f32 *value, f32 amount);
extern void battle_character_pop_draw_context(void);
extern void arena_free_list0_clone(void *);
extern int battle_command_task_abort_check(Callback *, u8 *);

static inline int EffectType(u32 flags) {
    if (flags & 0x80) return 1;
    if (flags & 0x40) return 2;
    if (flags & 0x10) return 3;
    return 0;
}

void battle_falling_particle_task(Task *task) {
    Payload *payload = task->payload;
    Particle *particle = payload->particle;
    RenderState record;
    EffectPacket packet;
    int mode;
    s32 i;

    switch (task->state) {
    case 0:
        battle_mld_add_reference(particle->resource1DC);
        task->state = 1;
        task->payload->handle = (void *)particle->resource1DC;
        task->payload->value = -1;
        /* fall through */
    case 1:
        if (particle->current < particle->start) {
            break;
        }
        task->state = 2;
        battle_vector_copy(&particle->base14, &particle->velocity20);
        /* fall through */
    case 2:
        particle->position8.x += particle->velocity20.x;
        particle->position8.y += particle->velocity20.y;
        particle->position8.z += particle->velocity20.z;
        if (particle->flags40 & 0x04000000) {
            particle->velocity20.y += particle->step2C;
        } else {
            particle->velocity20.x *= particle->scale30;
            particle->velocity20.y += particle->step2C;
            particle->velocity20.z *= particle->scale30;
        }

        if (particle->current >= particle->end || particle->position8.y < lbl_80348638) {
            if (particle->alpha48 <= particle->alphaStep49) {
                particle->alpha48 = 0;
                task->state = 0xFA;
            } else {
                particle->alpha48 -= particle->alphaStep49;
            }
        }

        if (particle->flags40 & 0x04000000) {
            if (particle->flags40 & 0x80000000) {
                float_store_zero_return_one(&payload->vector20, particle->position8.x, particle->position8.z);
                if (payload->vector20.x >= particle->position8.y) {
                    particle->velocity20.x *= particle->scale30;
                    particle->velocity20.z *= particle->scale30;
                    particle->position8.y = payload->vector20.x;
                    particle->base14.y *= particle->scale30;
                    particle->velocity20.y = particle->base14.y;
                    if (particle->velocity20.y < lbl_80348638) {
                        particle->velocity20.y *= lbl_80348648;
                    }
                    particle->bounce4A++;
                }
            }
            battle_vector_copy(&particle->position8, &particle->object58->position18);
            {
                render_texture_select_list(payload->resource8);
                draw_context_init_default(&record);
                if (draw_context_push(&record) != 0) {
                    f32 amount = (lbl_80348688 + (f32)particle->alpha48) / lbl_80348680;
                    battle_fragments_draw(&particle->effect54, amount);
                    battle_character_pop_draw_context();
                }
            }
        } else {
            particle->index3C = battle_effect_keyframe_value(particle->tick1D8, &particle->first1D4 - 0x80,
                                            particle->first1D4, particle->last1D6);
            if (particle->flags40 & 0x80000000) {
                float_store_zero_return_one(&payload->vector20, particle->position8.x, particle->position8.z);
                if (payload->vector20.x >= particle->position8.y) {
                    particle->position8.y = payload->vector20.x;
                    particle->velocity20.y = particle->base14.y * particle->scale30;
                    if (particle->velocity20.y < lbl_80348638) {
                        particle->velocity20.y *= lbl_80348648;
                    }
                    particle->bounce4A++;
                }
            }
            draw_context_init_default(&record);
            battle_draw_record_init_constants(&record.values[1]);
            if (particle->flags40 & 0x10000000) {
                record.values[7] = 8;
                record.values[8] = 10;
            }
            mode = EffectType(particle->flags44);
            if (draw_context_push(&record) != 0) {
                memset(&packet, 0, sizeof(packet));
                packet.state_38 = 0;
                packet.lower = particle->size34;
                packet.upper = particle->size34;
                packet.owner = particle->owner38;
                if (particle->index3C < 0) {
                    particle->index3C = 0;
                }
                packet.count = particle->index3C;
                battle_camera_copy_eye(&packet.direction);
                for (i = 0; i < 4; i++) {
                    packet.colors[i].red = 0xff;
                    packet.colors[i].green = 0xff;
                    packet.colors[i].blue = 0xff;
                    packet.colors[i].alpha = 0xff;
                    packet.colors[i].red = particle->alpha48;
                }
                battle_vector_copy(&particle->position8, &packet.position);
                battle_draw_camera_facing_quad(&packet, 0, 0, mode);
                draw_context_pop(0);
            }
            if (particle->flags40 & 0x08000000) {
                battle_particle_spawn_trailing_copy(particle, 10);
            }
        }
        particle->tick1D8++;
        break;
    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(particle->resource1DC);
        arena_free_list0_clone(particle);
        task->flags |= 0x40;
        battle_state.queued--;
        return;
    default:
        break;
    }

    particle->current++;
    if (particle->flags40 & 0x20000000) {
        if (particle->bounce4A >= particle->bounceLimit4C) {
            particle->current = particle->end;
        }
    }
    battle_command_task_abort_check(&particle->callback1E0, &task->state);
}
