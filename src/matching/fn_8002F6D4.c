typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn8002F6D4Inner {
    u8 pad_00[0x228];
    void *resource_228;
} Fn8002F6D4Inner;

typedef struct Fn8002F6D4State {
    u8 pad_00[0x4C];
    Fn8002F6D4Inner *inner_4C;
} Fn8002F6D4State;

typedef struct Fn8002F6D4Entry {
    u8 pad_00[0x24];
    Fn8002F6D4State *state_24;
} Fn8002F6D4Entry;

typedef struct Fn8002F6D4Record {
    u8 pad_00[8];
    void *resource_08;
    u8 pad_0C[0x18];
} Fn8002F6D4Record;

typedef struct Fn8002F6D4Global {
    u8 pad_00[0x194];
    void *history_194[10];
    u32 timer_1BC;
    u32 count_1C0;
} Fn8002F6D4Global;

extern Fn8002F6D4Entry *battle_character_tasks[12];
extern Fn8002F6D4Record lbl_8030A6D4[];
extern Fn8002F6D4Global battle_state;
extern s32 current_battle_phase;
extern s32 active_pad_index;

extern void battle_frame_end_hook_empty(void);
extern void battle_resource_node_destroy(void *resource, s32 mode);
extern void battle_actors_mark_by_model_kind(void);

/* Releases every character slot's held resource and stores the replacement;
 * inlined here as in retail (the replacement argument is the retail zero
 * register copied from the loop index). */
static inline void release_resources(void *replacement)
{
    s16 i;
    Fn8002F6D4Entry *entry;
    Fn8002F6D4Inner *inner;

    for (i = 0; i < 12; i++) {
        entry = battle_character_tasks[i];
        if (entry != 0) {
            inner = entry->state_24->inner_4C;
            if (inner->resource_228 != 0) {
                battle_resource_node_destroy(inner->resource_228, 1);
                inner->resource_228 = replacement;
            }
        }
    }
}

void battle_frame_end(void)
{
    void *resource;

    battle_frame_end_hook_empty();
    switch (current_battle_phase) {
    case 3:
        release_resources(0);
        break;
    }
    battle_actors_mark_by_model_kind();
    resource = lbl_8030A6D4[active_pad_index].resource_08;
    if (resource != 0) {
        battle_state.history_194[battle_state.count_1C0] = resource;
        battle_state.count_1C0++;
        if (battle_state.count_1C0 >= 10) {
            battle_state.count_1C0 = 0;
        }
        battle_state.timer_1BC = 0;
    } else {
        battle_state.timer_1BC++;
        if (battle_state.timer_1BC > 60) {
            battle_state.timer_1BC = 0;
            battle_state.count_1C0 = 0;
        }
    }
}
