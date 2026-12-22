typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct SelectionBytes {
    s8 primary;
    char pad1[3];
    s8 secondary;
} SelectionBytes;

typedef struct SelectionLeaf {
    char pad0[0x4C];
    SelectionBytes *values;
} SelectionLeaf;

typedef struct SelectionBranch {
    char pad0[0x24];
    SelectionLeaf *leaf;
} SelectionBranch;

typedef struct SelectionLink {
    char pad0[0x50];
    SelectionBranch *branch;
} SelectionLink;

typedef struct SelectionRoot {
    char pad0[0x24];
    SelectionLink *link;
} SelectionRoot;

extern SelectionRoot *battle_debug_root;
extern s32 battle_turn_slot;
extern s32 battle_previous_selected_slot;

void battle_selection_pair(s16 *primary, s16 *secondary)
{
    if (battle_debug_root != 0) {
        SelectionBytes *values =
            battle_debug_root->link->branch->leaf->values;
        *primary = values->primary;
        *secondary = values->secondary;
        return;
    }

    *primary = battle_turn_slot;
    *secondary = battle_previous_selected_slot;
    if (*secondary < 0 || *secondary >= 12) {
        *secondary = *primary;
    }
}
