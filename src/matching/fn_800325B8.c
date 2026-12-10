typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn800325B8State {
    char pad_00[0x06];
    s16 mode_06;
    char pad_08[0xE4];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x100];
    void *resource_1F4;
} Fn800325B8State;

typedef struct Fn800325B8Middle {
    char pad_00[0x4C];
    Fn800325B8State *state_4C;
} Fn800325B8Middle;

typedef struct Fn800325B8Root {
    char pad_00[0x24];
    Fn800325B8Middle *middle_24;
} Fn800325B8Root;

extern int battle_character_record_flag_80000(Fn800325B8Root *root);
extern int battle_character_restart_looping_motion(Fn800325B8Root *root);
extern void arena_free_list0_clone(void *resource);

void battle_actor_release_vertex_table(Fn800325B8Root *root) {
    Fn800325B8State *state = root->middle_24->state_4C;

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
