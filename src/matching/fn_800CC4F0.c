typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn800CC4F0Entry {
    s16 pad_00[2];
    s16 base_04;
    s16 range_06;
} Fn800CC4F0Entry;

typedef struct Fn800CC4F0Config {
    u8 pad_00[4];
    Fn800CC4F0Entry entries_04[1];
} Fn800CC4F0Config;

typedef struct Fn800CC4F0Owner {
    u8 pad_00[0x19];
    s8 state_19;
} Fn800CC4F0Owner;

typedef struct Fn800CC4F0Object {
    u8 pad_000[0x180];
    s32 timer_180;
    u8 pad_184[0x69];
    s8 kind_1ED;
    s8 base_1EE;
    s8 range_1EF;
    u8 pad_1F0[0x0C];
    s16 index_1FC;
    s16 timer_base_1FE;
    s16 timer_range_200;
    s16 count_202;
    s16 limit_204;
    u8 pad_206[0x5A];
    Fn800CC4F0Config *config_260;
} Fn800CC4F0Object;

typedef struct Fn800CC4F0Slot {
    u8 pad_00[0x24];
    void *data_24;
} Fn800CC4F0Slot;

extern const f32 lbl_80349270;

extern s32 game_rand(void);
extern s32 fade_layer_object_shown(Fn800CC4F0Object *object);
extern Fn800CC4F0Slot *route_actor_task_spawn(Fn800CC4F0Owner *owner, void *callback);
extern void words_copy_block(void *destination, void *source, s32 size);
extern void spawned_particle_randomize(Fn800CC4F0Object *object, void *output);
extern s32 spawner_burst_advance(Fn800CC4F0Object *object, Fn800CC4F0Config *config);
extern void spawned_particle_grid_task(void);
extern void spawned_particle_task(void);
extern void spawned_falling_particle_task(void);

void spawner_emit_particles(Fn800CC4F0Owner *owner, Fn800CC4F0Object *object)
{
    s32 count;
    s32 room;
    Fn800CC4F0Slot *slot;
    Fn800CC4F0Entry *entry;

    object->timer_180--;
    if (object->timer_180 > 0) {
        return;
    }
    if (fade_layer_object_shown(object) != 0) {
        if (object->config_260 != 0) {
            entry = object->config_260->entries_04;
            entry = &entry[object->index_1FC];
            count = entry->base_04 + (s32)((f32)entry->range_06 * (lbl_80349270 * (f32)game_rand()));
        } else {
            count = object->base_1EE + (s32)((f32)object->range_1EF * (lbl_80349270 * (f32)game_rand()));
        }
        room = object->limit_204 - object->count_202;
        while (count-- > 0 && room-- > 0) {
            switch (object->kind_1ED) {
            case 0:
                slot = route_actor_task_spawn(owner, spawned_particle_task);
                break;
            case 1:
                slot = route_actor_task_spawn(owner, spawned_particle_grid_task);
                break;
            case 2:
                slot = route_actor_task_spawn(owner, spawned_falling_particle_task);
                break;
            default:
                slot = 0;
                break;
            }
            if (slot != 0) {
                words_copy_block(slot->data_24, object, 0x270);
                spawned_particle_randomize(object, slot->data_24);
                object->count_202++;
            }
        }
    }
    if (object->config_260 != 0) {
        if (spawner_burst_advance(object, object->config_260) == 0) {
            owner->state_19 = 3;
        }
    } else {
        object->timer_180 = object->timer_base_1FE + (s32)((f32)object->timer_range_200 * (lbl_80349270 * (f32)game_rand()));
    }
}
