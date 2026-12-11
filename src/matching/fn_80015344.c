typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleMemberCopyColourRecord {
    u8 pad_00[0x1C];
    u32 field_1C;
} BattleMemberCopyColourRecord;

typedef struct BattleMemberCopyColourObject {
    s8 index_00;
    u8 pad_01[0x43];
    u32 field_44;
    u8 pad_48[0x194];
    void *field_1DC;
} BattleMemberCopyColourObject;

typedef struct BattleMemberCopyColourState {
    u8 pad_00[0x4C];
    BattleMemberCopyColourObject *object_4C;
} BattleMemberCopyColourState;

typedef struct BattleMemberCopyColourRoot {
    u8 pad_00[0x24];
    BattleMemberCopyColourState *state_24;
} BattleMemberCopyColourRoot;

extern BattleMemberCopyColourRecord *battle_members[];
extern BattleMemberCopyColourRoot *battle_character_find_by_id(s8 index);

void battle_member_copy_colour(s8 index)
{
    BattleMemberCopyColourRoot *root = battle_character_find_by_id(index);

    if (root != 0) {
        BattleMemberCopyColourObject *object = root->state_24->object_4C;

        if (object->field_1DC != 0) {
            object->field_44 = battle_members[object->index_00]->field_1C;
        }
    }
}
