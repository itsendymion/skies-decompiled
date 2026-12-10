typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8001D944Resource {
    u8 pad_00[0xC];
    char name_0C[1];
} Fn8001D944Resource;

typedef struct Fn8001D944Actor {
    s8 id_00;
    u8 pad_01[0x1DB];
    u32 field_1DC;
} Fn8001D944Actor;

typedef struct Fn8001D944Body {
    u8 pad_00[0x10];
    Fn8001D944Resource *resource_10;
    u8 pad_14[0x28];
    u32 flags_3C;
    u8 pad_40[0xC];
    Fn8001D944Actor *actor_4C;
} Fn8001D944Body;

typedef struct Fn8001D944Object {
    u8 pad_00[0x24];
    Fn8001D944Body *body_24;
} Fn8001D944Object;

extern Fn8001D944Object *battle_character_tasks[];
extern Fn8001D944Object *lbl_80347394;
extern s8 battle_name_classify_six_pairs(char *name);
extern s32 battle_slot_status_bits(u8 id, u32 mask);

static inline Fn8001D944Object *find_object(s8 id)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn8001D944Object *object;

        object = battle_character_tasks[index];
        if (object != 0 && object->body_24->actor_4C->id_00 == id) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

s32 battle_characters_on_opposite_sides(s8 id, Fn8001D944Object *object)
{
    s32 result;
    s8 kind;
    Fn8001D944Actor *actor;

    result = 0;
    actor = object->body_24->actor_4C;
    kind = actor->id_00;
    if (kind == id) {
        return 0;
    }
    if (actor->field_1DC == 0) {
        Fn8001D944Object *other;
        s8 first;
        s8 second;

        other = find_object(id);
        other = other != 0 ? other : find_object(0);
        first = battle_name_classify_six_pairs(object->body_24->resource_10->name_0C);
        second = battle_name_classify_six_pairs(other->body_24->resource_10->name_0C);
        if ((first < 0 && second < 0) || (first >= 0 && second >= 0)) {
            result = 0;
        } else {
            result = 1;
        }
        if (lbl_80347394->body_24->flags_3C & 0x4000) {
            if (result == 1) {
                result = 0;
            } else {
                result = 1;
            }
        }
        return result;
    } else {
        if (kind < 4 && id >= 4) {
            result = 1;
        }
        if (kind >= 4 && id < 4) {
            result = 1;
        }
        if (lbl_80347394 == 0 && battle_slot_status_bits(kind, 0x400000) != 0) {
            if (result == 1) {
                result = 0;
            } else {
                result = 1;
            }
        }
    }
    return result;
}
