typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Angles { int x, y, z; } Angles;
typedef struct Parameters { u8 pad[0x18]; u32 flags; } Parameters;
typedef struct Controller { u8 pad[0x10]; Parameters *parameters; } Controller;
typedef struct Task Task;
typedef struct Attachment { u32 first; Task *task; } Attachment;
typedef struct Effect { u32 first; Vec3 *origin; Angles *angles; u8 tail[0x70]; } Effect;
typedef struct Entry { Vec3 offset; u32 word0C; int countdown; u32 word14; } Entry;
typedef struct Owner {
    u8 pad00[0x38]; Vec3 position; Angles rotation;
    u8 pad50[0x64]; Vec3 offset; Angles offset_rotation;
    u8 padCC[0xAA]; s16 variant; u16 id;
    u8 pad17A[0x4E]; Controller *controller;
    u8 pad1CC[0xC]; Attachment *attachment;
    u8 pad1DC[0x30]; Angles result_angles;
    u8 pad218[0x14]; u16 count, cooldown;
    u8 pad230[0x1C]; Vec3 result_position; float radius;
    void *resource; Effect *effect;
} Owner;
struct Task { u8 pad00[0x19]; u8 state; u8 pad1A[10]; Owner *data; };
extern const Vec3 particle_burst_child_origin;
extern const float lbl_80348E14;
extern void particle_burst_child_task(void);
extern Task *effect_child_spawn(Task *, void (*)(void), u16, Controller *);
extern void *arena_allocate_counted_list0(int, u32);
extern void particle_burst_state_copy_jittered(Effect *, Effect *);
extern void render_matrix_set_identity(void *);
extern void render_matrix_translate(void *, float, float, float);
extern void render_matrix_rotate_zyx(void *, int, int, int);
extern void render_matrix_transform_point(void *, Vec3 *, Vec3 *);
extern void matrix_to_rotation_angles(void *, Angles *);
extern int game_rand(void);
extern void point_push_from_origin(Vec3 *, Vec3 *, float);

void particle_burst_spawn_children(Owner *owner)
{
    float matrix[4][4];
    Vec3 point;
    Task *child;
    Entry *entry;
    Task *emitter;
    Entry *base;
    Effect *effect;
    int i;

    i = 0;
    if (owner->attachment != 0) {
        emitter = owner->attachment->task;
    } else {
        return;
    }
    if (emitter == 0) {
        return;
    }
    base = emitter->data->resource;
    effect = emitter->data->effect;
    if (emitter->state != 1) {
        entry = base;
        for (; i < emitter->data->count; entry++, i++) {
            if (entry->countdown == 0) {
                child = effect_child_spawn(emitter, particle_burst_child_task, owner->id, owner->controller);
                child->data->effect = arena_allocate_counted_list0(1, 0x7C);
                particle_burst_state_copy_jittered(effect, child->data->effect);
                point = particle_burst_child_origin;
                render_matrix_set_identity(matrix);
                render_matrix_translate(matrix, owner->position.x, owner->position.y, owner->position.z);
                render_matrix_rotate_zyx(matrix, owner->rotation.x, owner->rotation.y, owner->rotation.z);
                render_matrix_translate(matrix, owner->offset.x, owner->offset.y, owner->offset.z);
                render_matrix_rotate_zyx(matrix, owner->offset_rotation.x, owner->offset_rotation.y, owner->offset_rotation.z);
                render_matrix_transform_point(matrix, &point, &emitter->data->result_position);
                matrix_to_rotation_angles(matrix, &emitter->data->result_angles);
                child->data->position.x = emitter->data->result_position.x + entry->offset.x;
                child->data->position.y = emitter->data->result_position.y + entry->offset.y;
                child->data->position.z = emitter->data->result_position.z + entry->offset.z;
                effect->origin = &emitter->data->result_position;
                effect->angles = &emitter->data->result_angles;
                point_push_from_origin(&child->data->position, effect->origin,
                    emitter->data->radius * (lbl_80348E14 * game_rand()));
                child->data->resource = emitter;
                if (owner->controller->parameters->flags & 0x80000) {
                    child->data->variant = child->data->controller->parameters->flags;
                }
                entry->countdown = emitter->data->cooldown;
            } else {
                entry->countdown--;
            }
        }
    }
}
