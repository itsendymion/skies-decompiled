typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActorReleaseVertexTableState {
    char pad_00[0x06];
    s16 mode_06;
    char pad_08[0xE4];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x100];
    void *resource_1F4;
} BattleActorReleaseVertexTableState;

typedef struct BattleActorReleaseVertexTableMiddle {
    char pad_00[0x4C];
    BattleActorReleaseVertexTableState *state_4C;
} BattleActorReleaseVertexTableMiddle;

typedef struct BattleActorReleaseVertexTableRoot {
    char pad_00[0x24];
    BattleActorReleaseVertexTableMiddle *middle_24;
} BattleActorReleaseVertexTableRoot;

extern int battle_character_record_flag_80000(BattleActorReleaseVertexTableRoot *root);
extern int battle_character_restart_looping_motion(BattleActorReleaseVertexTableRoot *root);
extern void arena_free_list0_clone(void *resource);

void battle_actor_release_vertex_table(BattleActorReleaseVertexTableRoot *root) {
    BattleActorReleaseVertexTableState *state = root->middle_24->state_4C;

    state->flags_EC &= ~0x400u;
    state->flags_F0 &= ~0x800u;

    if (state->resource_1F4 != 0) {
        if (*(void **)state->resource_1F4 != 0) {
            arena_free_list0_clone(*(void **)state->resource_1F4);
        }
        if (state->resource_1F4 != 0) {
            arena_free_list0_clone(state->resource_1F4);
        }
        state->resource_1F4 = 0;
    }

    if (state->mode_06 != 0x20) {
        if (state->mode_06 < 0x20) {
            if (state->mode_06 == 0x0B) {
                goto done;
            }
        }
        if (battle_character_record_flag_80000(root) == 0) {
            battle_character_restart_looping_motion(root);
        }
    }

done:
    return;
}
