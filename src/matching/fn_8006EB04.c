typedef unsigned char u8;
typedef unsigned int u32;

extern void *arena_allocate_tracked(int size);
extern void *memset(void *dest, int value, unsigned long count);
extern int arena_allocate_filled(void **out, int size, u8 value);

extern void *battle_resource_registry;
extern void *battle_mld_references;
extern void *battle_loaded_resources;
extern u32 battle_state[];

/* Allocates the resource list head, the MLD reference list head (id -1) and
   the 128-entry resource table (terminated by id -1). */
void battle_resource_allocate_lists(void) {
    void *ptr;

    ptr = arena_allocate_tracked(0x44);
    battle_loaded_resources = ptr;
    memset(ptr, 0, 0x44);

    battle_state[0] = 0x100;

    ptr = arena_allocate_tracked(0x14);
    battle_mld_references = ptr;
    memset(ptr, 0, 0x14);

    *(int *)battle_mld_references = -1;
    arena_allocate_filled(&battle_resource_registry, 0xE00, 0);
    *(int *)battle_resource_registry = -1;
}
