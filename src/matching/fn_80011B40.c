typedef unsigned int u32;

typedef struct Key {
    u32 time;
    float x;
    float y;
    float z;
} Key;

typedef struct KeyTable {
    Key *keys;
    u32 unused;
    u32 count;
} KeyTable;

typedef struct KeyStream {
    KeyTable *table;
    u32 duration;
} KeyStream;

typedef struct Animation {
    KeyStream *first;
    KeyStream *second;
    u32 duration;
    u32 first_index;
    u32 second_index;
    float step;
    float time;
    float first_value[3];
    float second_value[3];
} Animation;

extern void battle_vector_copy(float *src, float *dst);

int battle_key_animation_step_two_stream(Animation *animation) {
    KeyTable *first_table;
    KeyTable *second_table;
    Key *keys;
    struct { float x, y, z; } delta;
    int result = 0;

    animation->duration = animation->first->duration;
    animation->time += animation->step;
    if (animation->time >= (float)animation->duration) {
        return 1;
    }

    first_table = animation->first->table;
    second_table = animation->second->table;
    keys = first_table->keys;
    while (first_table->count > animation->first_index) {
        if (animation->time == (float)keys[animation->first_index].time) {
            battle_vector_copy(&keys[animation->first_index].x, animation->first_value);
            break;
        }
        if ((float)keys[animation->first_index].time > animation->time) {
            delta.x = keys[animation->first_index].x -
                keys[animation->first_index - 1].x;
            delta.y = keys[animation->first_index].y -
                keys[animation->first_index - 1].y;
            delta.z = keys[animation->first_index].z -
                keys[animation->first_index - 1].z;
            animation->first_value[0] = keys[animation->first_index - 1].x +
                delta.x * animation->time / (float)keys[animation->first_index].time;
            animation->first_value[1] = keys[animation->first_index - 1].y +
                delta.y * animation->time / (float)keys[animation->first_index].time;
            animation->first_value[2] = keys[animation->first_index - 1].z +
                delta.z * animation->time / (float)keys[animation->first_index].time;
            break;
        }
        result = 2;
        animation->first_index++;
    }

    keys = second_table->keys;
    while (second_table->count > animation->second_index) {
        if (animation->time == (float)keys[animation->second_index].time) {
            battle_vector_copy(&keys[animation->second_index].x, animation->second_value);
            break;
        }
        if ((float)keys[animation->second_index].time > animation->time) {
            delta.x = keys[animation->second_index].x -
                keys[animation->second_index - 1].x;
            delta.y = keys[animation->second_index].y -
                keys[animation->second_index - 1].y;
            delta.z = keys[animation->second_index].z -
                keys[animation->second_index - 1].z;
            animation->second_value[0] = keys[animation->second_index - 1].x +
                delta.x * animation->time / (float)keys[animation->second_index].time;
            animation->second_value[1] = keys[animation->second_index - 1].y +
                delta.y * animation->time / (float)keys[animation->second_index].time;
            animation->second_value[2] = keys[animation->second_index - 1].z +
                delta.z * animation->time / (float)keys[animation->second_index].time;
            break;
        }
        result = 2;
        animation->second_index++;
    }
    return result;
}
