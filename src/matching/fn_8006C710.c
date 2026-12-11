typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BattleQueueModelArchivesEntry {
    int kind;
    void *payload;
    char name[0x10];
    void *owner;
} BattleQueueModelArchivesEntry;

typedef struct BattleQueueModelArchivesNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} BattleQueueModelArchivesNode;

typedef struct BattleQueueModelArchivesGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
} BattleQueueModelArchivesGlobals;

extern BattleQueueModelArchivesEntry *battle_resource_registry;
extern void *task_layer4;
extern char battle_model_archive_name[];
extern BattleQueueModelArchivesGlobals battle_state;

extern int fn_8025EF88(char *left, char *right);
extern char *fn_8025F120(char *destination, char *source);
extern void *aram_cache_read_back(s32 arg);
extern void battle_register_enemy_model_links(void);
extern void battle_queue_party_piece_models(void);
extern BattleQueueModelArchivesNode *task_set_task(void *owner, void (*callback)(void));
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void battle_character_loader_task(void);

static inline void RegisterName(BattleQueueModelArchivesEntry *entries, char *name, void *owner)
{
    s16 index;

    index = 0;

    while (entries[index].kind > 0) {
        if (fn_8025EF88(name, entries[index].name) == 0) {
            return;
        }

        index++;
        if (index >= 128) {
            return;
        }
    }

    fn_8025F120(entries[index].name, name);
    entries[index].kind = 9999999;
    entries[index].payload = 0;
    entries[index].owner = owner;
    entries[index + 1].kind = -1;
}

static inline int AcquireFlag(void)
{
    if ((battle_state.flags_6C & 0x80000000) != 0) {
        return 0;
    }
    battle_state.flags_6C |= 0x80000000;
    return 1;
}

void battle_queue_model_archives(s8 mode, u8 arg)
{
    BattleQueueModelArchivesNode *node;

    battle_resource_registry->kind = -1;
    if (mode == 0) {
        RegisterName(battle_resource_registry, battle_model_archive_name, 0);
        battle_resource_registry->payload = aram_cache_read_back(7);
    }
    battle_register_enemy_model_links();
    battle_queue_party_piece_models();
    if (AcquireFlag()) {
        node = task_set_task(task_layer4, battle_character_loader_task);
        arena_allocate_filled(&node->payload_24, 0xAC, 0);
        *(BattleQueueModelArchivesEntry **)(node->payload_24 + 0x4) = battle_resource_registry;
        node->payload_24[0xA8] = arg;
    }
}
