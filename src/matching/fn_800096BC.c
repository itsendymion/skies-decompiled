typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleResourceLoadCommonTablesEntry {
    u8 data[0x10];
} BattleResourceLoadCommonTablesEntry;

typedef struct BattleResourceLoadCommonTablesResource {
    u8 pad_00[0x10];
    BattleResourceLoadCommonTablesEntry entries_10[1];
} BattleResourceLoadCommonTablesResource;

typedef struct BattleResourceLoadCommonTablesResourcePair {
    void *owner;
    BattleResourceLoadCommonTablesResource *resource;
} BattleResourceLoadCommonTablesResourcePair;

typedef struct BattleResourceLoadCommonTablesGlobals {
    u8 pad_00[0x0C];
    BattleResourceLoadCommonTablesEntry *entries_0C;
    BattleResourceLoadCommonTablesEntry *entries_10;
    u8 pad_14[0x16C];
    void *tree_180;
    void *tree_184;
} BattleResourceLoadCommonTablesGlobals;

extern BattleResourceLoadCommonTablesGlobals battle_state;
extern BattleResourceLoadCommonTablesResource *aram_cache_read_back(s32 resource_index);
extern BattleResourceLoadCommonTablesEntry *battle_resource_unpack_table(
    BattleResourceLoadCommonTablesEntry *old_entries,
    BattleResourceLoadCommonTablesEntry *entries,
    void *owner,
    BattleResourceLoadCommonTablesResource *resource);
extern void *battle_match_build_tree(BattleResourceLoadCommonTablesEntry *entries);

void battle_resource_load_common_tables(void) {
    BattleResourceLoadCommonTablesResourcePair pair;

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
