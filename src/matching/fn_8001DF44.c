typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct Fn8001DF44Object Fn8001DF44Object;

extern Fn8001DF44Object *battle_character_tasks[];
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);

static inline Fn8001DF44Object *find_object(s8 id)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn8001DF44Object *candidate = battle_character_tasks[index];

        if (candidate != 0 &&
            *(s8 *)(*(u8 **)(*(u8 **)((u8 *)candidate + 0x24) + 0x4C)) == id) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

s32 battle_object_copy_registry_position(Fn8001DF44Object *object, Vec3f *output)
{
    s8 id;
    Fn8001DF44Object *selected;

    id = *(s8 *)(*(u8 **)(*(u8 **)((u8 *)object + 0x24) + 0x4C) + 4);
    selected = find_object(id);
    selected = selected != 0 ? selected : find_object(0);
    if (selected == 0) {
        return 0;
    }

    battle_vector_copy(
        (Vec3f *)(*(u8 **)((u8 *)selected + 0x24) + 0x1C), output);
    return 1;
}
