typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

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

typedef struct SelectionSlot {
    char pad0[4];
    s8 value;
    char pad5[0xB];
} SelectionSlot;

typedef struct ObjectState {
    s8 index;
    char pad1[0xEF];
    u32 flags;
} ObjectState;

typedef struct ObjectMiddle {
    char pad0[0x4C];
    ObjectState *state;
} ObjectMiddle;

typedef struct ObjectEntry {
    char pad0[0x24];
    ObjectMiddle *middle;
} ObjectEntry;

extern SelectionRoot *battle_debug_root;
extern s32 current_battle_phase;
extern s8 acting_battle_slot;
extern SelectionSlot battle_slots[];
extern ObjectEntry *battle_character_tasks[];

static inline ObjectEntry *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        ObjectEntry *entry = battle_character_tasks[index];

        if (entry != 0 && entry->middle->state->index == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

int battle_selection_pair_resolved(s16 *primary, s16 *secondary)
{
    if (battle_debug_root != 0) {
        SelectionBytes *values =
            battle_debug_root->link->branch->leaf->values;
        *primary = values->primary;
        *secondary = values->secondary;
        goto done;
    }

    if (current_battle_phase <= 0) {
        *primary = 0;
        *secondary = 0;
        return -1;
    }

    *primary = acting_battle_slot;
    *secondary = battle_slots[*primary].value;
    if (*secondary < 0 || *secondary >= 12) {
        *secondary = *primary;
    }

    {
        s16 requested = *secondary;
        ObjectEntry *entry = find_object((s8)requested);

        entry = entry != 0 ? entry : find_object(0);
        if ((entry->middle->state->flags & 0x4u) != 0) {
            s16 saved = *primary;
            *secondary = saved;
            *primary = requested;
            return 1;
        }
    }

done:
    return 0;
}
