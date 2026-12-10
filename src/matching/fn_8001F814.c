typedef signed char s8;
typedef signed int s32;
typedef float f32;

typedef struct ActorState {
    s8 id;
} ActorState;

typedef struct ActorData {
    char pad_00[0x1C];
    f32 x_1C;
    char pad_20[4];
    f32 y_24;
    char pad_28[4];
    s32 angle_2C;
    char pad_30[0x1C];
    ActorState *state_4C;
} ActorData;

typedef struct Actor {
    char pad_00[0x24];
    ActorData *data_24;
} Actor;

extern Actor *battle_character_tasks[14];
extern s8 battle_actor_classify_state_record(ActorState *state);
extern s32 battle_heading_to_point(f32 *object, f32 x, f32 y);

static inline Actor *find_actor(s8 id)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Actor *candidate = battle_character_tasks[index];

        if (candidate != 0 && candidate->data_24->state_4C->id == id) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

static inline Actor *find_actor_or_default(s8 id)
{
    Actor *selected = find_actor(id);

    return selected != 0 ? selected : find_actor(0);
}

void battle_character_face_character(s8 first_id, s8 second_id)
{
    Actor *first = find_actor_or_default(first_id);

    if (battle_actor_classify_state_record(first->data_24->state_4C) == 0) {
        Actor *second = find_actor_or_default(second_id);

        first->data_24->angle_2C =
            battle_heading_to_point((f32 *)first->data_24,
                        second->data_24->x_1C,
                        second->data_24->y_24);
    }
}
