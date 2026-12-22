typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Entity {
    s8 id;
    u8 pad01[0x163];
    f32 value;
} Entity;

typedef struct Owner {
    u8 pad00[8];
    void *resource;
} Owner;

typedef struct Payload {
    u8 pad00[0x10];
    Owner *owner;
    u8 pad14[8];
    Vec3 position;
    u8 pad28[0x14];
    u32 flags;
    u8 pad40[0xC];
    void *extension;
    s32 resourceId;
    s32 field54;
} Payload;

typedef struct Node {
    u8 pad00[0x18];
    u8 flags;
    u8 state;
    u8 pad1a[0xA];
    Payload *payload;
} Node;

typedef struct Config {
    u8 pad00[6];
    s16 flags06;
    s32 resourceId;
    u8 pad0c[4];
    u32 flags;
    s16 start;
    s16 end;
    s16 mode;
    s16 randomCount;
} Config;

typedef struct Animation {
    void *first;
    void *second;
    u32 duration;
    u32 firstIndex;
    u32 secondIndex;
    f32 step;
    f32 time;
    Vec3 firstValue;
    Vec3 secondValue;
} Animation;

typedef struct Work {
    u8 pad00[0x20];
    Vec3 first;
    Vec3 delta;
    Vec3 second;
    u8 pad44[0x28];
    s16 frame;
    u8 pad6e[2];
    Node *origin;
    Node *attached;
    s16 id;
    u8 pad7a[2];
    Vec3 offset;
    Animation animation;
    u8 padbc[4];
    Config *config;
} Work;

typedef struct Director {
    u8 pad00[0x6C];
    u32 flags;
    u8 pad70[0x154];
    s32 pending;
} Director;

extern Node *battle_debug_root;
extern u32 battle_debug_flags;
extern s16 battle_slot_wait_bits;
extern Director battle_state;
extern const f32 lbl_80348704;
extern const f32 lbl_80348708;

extern void battle_mld_add_reference(s32 resourceId);
extern void battle_mld_file_id_release(s32 resourceId);
extern s32 game_rand(void);
extern s32 battle_model_record_read_chunk_value(void *resource, void *out, s16 streamIndex, s32 record);
extern void battle_object_copy_registry_position(Node *node, Vec3 *out);
extern Node *battle_character_resolve_partner(Node *node);
extern void battle_character_last_node_position(Node *node, Vec3 *out);
extern void battle_camera_install_body(u8 kind, void *work);
extern s32 battle_key_animation_step_two_stream(Animation *animation);
extern void battle_object_local_to_world(Vec3 *in, Vec3 *out, Node *node);
extern void battle_vector_copy(const Vec3 *in, Vec3 *out);
extern void direction_angles_from_a_to_b(Vec3 *out, const Vec3 *a, const Vec3 *b);
extern void battle_characters_set_fade_near_eye(s8 id, s32 value);
extern void battle_character_unfade(s16 id, s32 value);
extern void battle_availability_bit_clear_if_inactive(s32 id);
extern void battle_camera_release_body(u8 kind, void *work);
extern void arena_free_list0_clone(void *work);
extern void battle_command_task_abort_check(Config *config, u8 *state);

static inline s32 RandomBelow(Work *work) {
    if (work->config->randomCount == 0) {
        return 0;
    }
    return (s16)(game_rand() % work->config->randomCount);
}

void battle_camera_path_effect_task(Node *task) {
    Payload *payload = task->payload;
    Work *work = payload->extension;
    Vec3 position;
    Vec3 other;
    s32 streamIndex;
    s32 variant;
    s16 result;

    switch (task->state) {
    case 0:
        if ((battle_debug_root != 0 && (battle_debug_root->payload->flags & 0x80)) ||
            (battle_debug_flags & 0x40000000)) {
            task->state = 4;
            return;
        }
        battle_mld_add_reference(work->config->resourceId);
        task->payload->resourceId = work->config->resourceId;
        task->payload->field54 = -1;
        task->state = 1;
        switch (work->config->resourceId) {
        case 0x757E20:
            work->config->flags06 |= 0x2000;
            break;
        }
    case 1:
        if (work->frame < work->config->start) {
            break;
        }
        if (work->config->randomCount != 0) {
            variant = RandomBelow(work);
        } else {
            variant = 0;
        }
        streamIndex = variant * 2;
        if (battle_model_record_read_chunk_value(payload->owner->resource, &work->animation.first, streamIndex, 0) == 0) {
            task->state = 250;
            return;
        }
        {
            extern s32 battle_model_record_read_chunk_value();

            if (battle_model_record_read_chunk_value(payload->owner->resource, &work->animation.second,
                            (s16)streamIndex + 1, 0) == 0) {
                task->state = 250;
                return;
            }
        }
        work->animation.step = lbl_80348704;

        switch (work->config->mode) {
        case 1:
            battle_object_copy_registry_position(work->origin, &position);
            work->offset.x = position.x - work->origin->payload->position.x;
            work->offset.y = position.y - work->origin->payload->position.y;
            work->offset.z = position.z - work->origin->payload->position.z;
        case 0:
            work->attached = work->origin;
            break;
        case 3:
            work->attached = battle_character_resolve_partner(work->origin);
            break;
        case 2:
        case 6:
            work->attached = 0;
            break;
        case 4:
            work->attached = work->origin;
            battle_character_last_node_position(work->origin, &position);
            work->offset.x = position.x - work->origin->payload->position.x;
            work->offset.y = position.y - work->origin->payload->position.y;
            work->offset.z = position.z - work->origin->payload->position.z;
            break;
        case 5:
            battle_object_copy_registry_position(work->origin, &position);
            work->offset.x = position.x - work->origin->payload->position.x;
            work->offset.y = position.y - work->origin->payload->position.y;
            work->offset.z = position.z - work->origin->payload->position.z;
            work->attached = battle_character_resolve_partner(work->origin);
            battle_character_last_node_position(work->attached, &other);
            work->offset.y += other.y;
            work->attached = work->origin;
            break;
        }

        switch (work->config->mode) {
        case 1:
        case 3:
        case 5:
            work->id = ((Entity *)battle_character_resolve_partner(work->origin)->payload->extension)->id;
            break;
        case 0:
        case 4:
        case 6:
            work->id = ((Entity *)work->origin->payload->extension)->id;
            break;
        case 2:
            work->id = -1;
            break;
        }

        task->state = 3;
        battle_camera_install_body(1, work);
    case 3:
        result = battle_key_animation_step_two_stream(&work->animation);
        result = (u8)result;
        if (result == 1) {
            if (!(work->config->flags & 0x08000000)) {
                work->animation.time = lbl_80348708;
                work->animation.firstIndex = 0;
                work->animation.secondIndex = 0;
                result = (u8)battle_key_animation_step_two_stream(&work->animation);
            } else if (work->config->start >= work->config->end) {
                task->state = 250;
                return;
            }
        }
        if (work->config->start < work->config->end && work->frame >= work->config->end) {
            task->state = 250;
            return;
        }
        if (result != 1) {
            if (work->attached != 0) {
                battle_object_local_to_world(&work->animation.firstValue, &work->first, work->attached);
                battle_object_local_to_world(&work->animation.secondValue, &work->second, work->attached);
                work->first.x += work->offset.x;
                work->second.x += work->offset.x;
                work->first.y += work->offset.y;
                work->second.y += work->offset.y;
                work->first.z += work->offset.z;
                work->second.z += work->offset.z;
            } else {
                battle_vector_copy(&work->animation.firstValue, &work->first);
                battle_vector_copy(&work->animation.secondValue, &work->second);
                work->first.y += work->origin->payload->position.y;
                work->second.y += work->origin->payload->position.y;
            }
            direction_angles_from_a_to_b(&work->delta, &work->second, &work->first);
        }
        if (!(battle_state.flags & 0x20000)) {
            battle_characters_set_fade_near_eye((s8)work->id, -1);
            battle_character_unfade(work->id, 0);
            if (work->config->flags & 0x20) {
                switch (work->config->mode) {
                case 0:
                case 4:
                case 6:
                    ((Entity *)work->origin->payload->extension)->value = lbl_80348708;
                    break;
                case 1:
                case 3:
                case 5: {
                    Node *parent = battle_character_resolve_partner(work->origin);

                    ((Entity *)parent->payload->extension)->value = lbl_80348708;
                    break;
                }
                case 2:
                    break;
                }
            }
        }
        break;
    case 249:
    case 250:
        task->state = 5;
    case 5:
        if (battle_debug_root == 0) {
            battle_availability_bit_clear_if_inactive(((Entity *)work->origin->payload->extension)->id);
        }
        battle_mld_file_id_release(work->config->resourceId);
        battle_camera_release_body(1, work);
        arena_free_list0_clone(work);
        task->flags |= 0x40;
        battle_state.pending--;
        return;
    case 4:
        arena_free_list0_clone(work);
        task->flags |= 0x40;
        battle_state.pending--;
        return;
    }

    work->frame++;
    if (work->frame < work->config->end && battle_debug_root == 0) {
        battle_slot_wait_bits |= 1U << ((Entity *)work->origin->payload->extension)->id;
    }
    battle_command_task_abort_check(work->config, &task->state);
}
