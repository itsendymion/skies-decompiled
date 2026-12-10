typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct Fn8006D080Child {
    u32 field_0;
    void *field_4;
    void *field_8;
} Fn8006D080Child;

typedef struct Fn8006D080Record {
    char pad_0[0x14];
    Fn8006D080Child *child;
    char pad_18[8];
    void *field_20;
    char pad_24[0x44];
} Fn8006D080Record;

typedef struct Fn8006D080List {
    u32 count;
    Fn8006D080Record *records;
} Fn8006D080List;

typedef struct Fn8006D080State {
    u32 field_0;
    char pad_4[4];
    Fn8006D080List *list;
    char pad_C[0x20];
    void *field_2C;
    void *field_30;
    struct Fn8006D080State *prev;
    struct Fn8006D080State *next;
} Fn8006D080State;

extern u32 battle_state[];

extern void battle_resource_free_table(void *arg0);
extern void arena_free_list0_clone(void *arg0);
extern void texture_cache_release_archive(void *arg0, s32 arg1);
extern void texture_cache_release_list(void *arg0, s32 arg1);

/* Destroys a 0x44-byte resource node: frees its attachments, optionally
   releases the resource tables of its payload records, unlinks it from the
   battle_loaded_resources list and frees the payload list and the node. */
void battle_resource_node_destroy(Fn8006D080State *state, s32 destroyChildren) {
    Fn8006D080State *next;
    Fn8006D080State *prev;

    if (state->field_2C != 0) {
        arena_free_list0_clone(state->field_2C);
    }

    if (state->field_30 != 0) {
        battle_resource_free_table(state->field_30);
    }

    if (destroyChildren != 0) {
        Fn8006D080Child *child;
        u32 index;
        u16 i = 0;
        Fn8006D080List *list = state->list;

        while ((index = i) < list->count) {
            Fn8006D080Record *records = list->records;

            /* Retail reads record 0 here; `child` stays uninitialised or stale otherwise. */
            if (records->child->field_0 != 0) {
                child = records[index].child->field_4;
            }

            /* Record 0's table, released on every iteration (retail). */
            if (records->field_20 != 0 && *(u32 *)records->field_20 != 0) {
                texture_cache_release_list(records->field_20, 0);
            }

            if (child != 0 && child->field_8 != 0) {
                texture_cache_release_list(&child->field_8, 0);
            }

            i++;
        }

        texture_cache_release_archive(list, 0);
    }

    next = state->next;
    prev = state->prev;
    if (next != 0) {
        next->prev = prev;
    } else if (destroyChildren != 0) {
        if (prev != 0) {
            battle_state[0] = prev->field_0;
        } else {
            /* Same value battle_resource_allocate_lists initialises it to. */
            battle_state[0] = 0x100;
        }
    }

    if (prev != 0) {
        prev->next = next;
    }

    arena_free_list0_clone(state->list);
    arena_free_list0_clone(state);
}
