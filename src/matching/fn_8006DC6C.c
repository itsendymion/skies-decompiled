typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStartCharacterFileLoaderDescriptor {
    char pad_0[0x24];
    void *payload;
} BattleStartCharacterFileLoaderDescriptor;

extern u8 battle_state[];
extern void *battle_resource_registry;
extern void *task_layer4;

extern void battle_loader_fetch_character_files_task(void *);
extern int arena_allocate_filled(void **out, int size, u8 value);
extern BattleStartCharacterFileLoaderDescriptor *task_set_task(void *arg0, void (*arg1)(void *));

int battle_start_character_file_loader(void) {
    u32 *flags = (u32 *)(battle_state + 0x6C);
    BattleStartCharacterFileLoaderDescriptor *descriptor;
    int claimed;

    if ((*flags & 0x80000000) != 0) {
        claimed = 0;
    } else {
        *flags |= 0x80000000;
        claimed = 1;
    }

    if (claimed == 0) {
        return 0;
    }

    descriptor = task_set_task(task_layer4, battle_loader_fetch_character_files_task);
    arena_allocate_filled(&descriptor->payload, 0xAC, 0);
    *(void **)((u8 *)descriptor->payload + 4) = battle_resource_registry;
    return 1;
}
