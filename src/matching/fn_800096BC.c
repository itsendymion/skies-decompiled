typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn800096BCEntry {
    u8 data[0x10];
} Fn800096BCEntry;

typedef struct Fn800096BCResource {
    u8 pad_00[0x10];
    Fn800096BCEntry entries_10[1];
} Fn800096BCResource;

typedef struct Fn800096BCResourcePair {
    void *owner;
    Fn800096BCResource *resource;
} Fn800096BCResourcePair;

typedef struct Fn800096BCGlobals {
    u8 pad_00[0x0C];
    Fn800096BCEntry *entries_0C;
    Fn800096BCEntry *entries_10;
    u8 pad_14[0x16C];
    void *tree_180;
    void *tree_184;
} Fn800096BCGlobals;

extern Fn800096BCGlobals battle_state;
extern Fn800096BCResource *aram_cache_read_back(s32 resource_index);
extern Fn800096BCEntry *battle_resource_unpack_table(
    Fn800096BCEntry *old_entries,
    Fn800096BCEntry *entries,
    void *owner,
    Fn800096BCResource *resource);
extern void *battle_match_build_tree(Fn800096BCEntry *entries);

void battle_resource_load_common_tables(void) {
    Fn800096BCResourcePair pair;

    pair.owner = aram_cache_read_back(5);
    pair.resource = pair.owner;
    battle_state.entries_0C = battle_resource_unpack_table(
        battle_state.entries_0C,
        pair.resource->entries_10,
        pair.owner,
        pair.resource);
    battle_state.tree_180 = battle_match_build_tree(battle_state.entries_0C);

    pair.owner = aram_cache_read_back(6);
    pair.resource = pair.owner;
    battle_state.entries_10 = battle_resource_unpack_table(
        battle_state.entries_10,
        pair.resource->entries_10,
        pair.owner,
        pair.resource);
    battle_state.tree_184 = battle_match_build_tree(battle_state.entries_10);
}
