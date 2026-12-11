typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStartCharacterArchiveLoaderDescriptor {
    char pad_0[0x24];
    void *payload;
} BattleStartCharacterArchiveLoaderDescriptor;

extern u8 battle_state[];
extern void *task_layer4;

extern void battle_loader_fetch_model_archives_task(void *);
extern int arena_allocate_filled(void **out, int size, u8 value);
extern BattleStartCharacterArchiveLoaderDescriptor *task_set_task(void *arg0, void (*arg1)(void *));

int battle_start_character_archive_loader(void *arg0, s16 arg1, s16 arg2) {
    u32 *flags = (u32 *)(battle_state + 0x6C);
    BattleStartCharacterArchiveLoaderDescriptor *descriptor;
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

    descriptor = task_set_task(task_layer4, battle_loader_fetch_model_archives_task);
    arena_allocate_filled(&descriptor->payload, 0xAC, 0);
    *(void **)((u8 *)descriptor->payload + 0x94) = arg0;
    *(s16 *)((u8 *)descriptor->payload + 0x98) = arg1;
    *(s16 *)((u8 *)descriptor->payload + 0x9A) = arg2;
    return 1;
}
