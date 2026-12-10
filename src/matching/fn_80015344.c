typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80015344Record {
    u8 pad_00[0x1C];
    u32 field_1C;
} Fn80015344Record;

typedef struct Fn80015344Object {
    s8 index_00;
    u8 pad_01[0x43];
    u32 field_44;
    u8 pad_48[0x194];
    void *field_1DC;
} Fn80015344Object;

typedef struct Fn80015344State {
    u8 pad_00[0x4C];
    Fn80015344Object *object_4C;
} Fn80015344State;

typedef struct Fn80015344Root {
    u8 pad_00[0x24];
    Fn80015344State *state_24;
} Fn80015344Root;

extern Fn80015344Record *battle_members[];
extern Fn80015344Root *battle_character_find_by_id(s8 index);

void battle_member_copy_colour(s8 index)
{
    Fn80015344Root *root = battle_character_find_by_id(index);

    if (root != 0) {
        Fn80015344Object *object = root->state_24->object_4C;

        if (object->field_1DC != 0) {
            object->field_44 = battle_members[object->index_00]->field_1C;
        }
    }
}
