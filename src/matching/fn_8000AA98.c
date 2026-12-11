typedef signed short s16;

typedef struct BattleSharedStateReleaseEntriesState {
    s16 count_0;
    char pad_2[0x402];
    void *owned_404[32];
    void *slots_484[32];
} BattleSharedStateReleaseEntriesState;

extern BattleSharedStateReleaseEntriesState battle_stage_files;
extern void arena_free_list2(void *object);

void battle_shared_state_release_entries(void) {
    int i;

    for (i = 0; i < battle_stage_files.count_0; i++) {
        if (battle_stage_files.owned_404[i] != 0) {
            arena_free_list2(battle_stage_files.owned_404[i]);
            battle_stage_files.owned_404[i] = 0;
        }
    }

    for (i = 0; i < 32; i++) {
        if (battle_stage_files.slots_484[i] != 0) {
            battle_stage_files.slots_484[i] = 0;
        }
    }
}
