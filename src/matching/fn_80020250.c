typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef struct Event {
    u8 pad[8];
    u32 flags;
    u8 rest[12];
} Event;
typedef struct Middle {
    u8 pad[0x4C];
    u8 *actor;
} Middle;
typedef struct Object {
    u8 pad[0x24];
    Middle *middle;
} Object;
extern Object *battle_character_tasks[14];
extern int current_battle_phase;
extern void *battle_resource_registry;
extern s16 battle_actor_find_record_with_callback(Middle *, s16, int, int);
extern int battle_action_collect_candidates(Object *, void *, s16, int), battle_start_character_file_loader(void);
extern void battle_actor_derive_request_bits(Object *);
static inline Object *find_object(s8 value) {
    s8 i;
    for (i = 0; i < 14; i++) {
        Object *o = battle_character_tasks[i];
        if (o && *(s8 *)o->middle->actor == value)
            return battle_character_tasks[i];
    }
    return 0;
}
static inline Object *find_default(s8 value) {
    Object *o = find_object(value);
    return o ? o : find_object(0);
}
int battle_object_switch_to_event(Object *object, s16 event, s8 value) {
    Middle *middle = object->middle;
    u8 *actor = middle->actor;
    s16 index;
    if (*(u32 *)(actor + 0xEC) & 0x100) {
        if (event != 15)
            return 0;
        *(u32 *)(actor + 0xEC) &= ~0x100U;
    }
    index = battle_actor_find_record_with_callback(middle, event, 0, 0);
    if (index >= 0) {
        if (*(s16 *)(actor + 6) != event ||
            ((*(Event **)(actor + 0xDC))[index].flags & 0x4000000)) {
            u8 *source;
            *(s16 *)(actor + 0x1C) = *(s16 *)(actor + 6);
            *(s16 *)(actor + 6) = event;
            *(s16 *)(actor + 8) = -1;
            *(s16 *)(actor + 0x12) = 0;
            *(s16 *)(actor + 0xE8) = *(s16 *)(actor + 0xE4);
            *(s16 *)(actor + 0xE4) = index;
            *(int *)(actor + 0x134) = 0;
            *(s16 *)(actor + 0x20C) = event;
            *(s16 *)(actor + 0x20E) = -1;
            *(s8 *)(actor + 0x48) = value;
            source = find_default(value)->middle->actor;
            *(s16 *)(actor + 0x4A) = *(s16 *)(source + 6);
            *(s16 *)(actor + 0x4C) = *(s16 *)(source + 8);
            if (current_battle_phase == 7 && !(*(u32 *)(actor + 0xF0) & 0x8000)) {
                if (battle_action_collect_candidates(object, battle_resource_registry, event, -1))
                    battle_start_character_file_loader();
            }
            battle_actor_derive_request_bits(object);
            return 1;
        }
    }
    return 0;
}
