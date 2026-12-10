typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800152A0Record {
    u8 pad_00[0x1C];
    u32 field_1C;
} Fn800152A0Record;

typedef struct Fn800152A0Object {
    s8 index_00;
    u8 pad_01[0x43];
    u32 field_44;
    u8 pad_48[0x8];
    u32 flags_50;
    u8 pad_54[0x188];
    void *field_1DC;
} Fn800152A0Object;

typedef struct Fn800152A0Child {
    u8 pad_00[0x4C];
    Fn800152A0Object *object_4C;
} Fn800152A0Child;

typedef struct Fn800152A0Root {
    u8 pad_00[0x24];
    Fn800152A0Child *child_24;
} Fn800152A0Root;

extern Fn800152A0Record *battle_members[];
extern Fn800152A0Root *battle_character_find_by_id(s8 index);

void battle_members_copy_colours(void)
{
    s8 index;

    for (index = 0; index < 12; index++) {
        Fn800152A0Root *root = battle_character_find_by_id(index);

        if (root != 0 && !(root->child_24->object_4C->flags_50 & 0x01000000)) {
            root = battle_character_find_by_id(index);
            if (root != 0) {
                Fn800152A0Object *object = root->child_24->object_4C;

                if (object->field_1DC != 0) {
                    object->field_44 = battle_members[object->index_00]->field_1C;
                }
            }
        }
    }
}
