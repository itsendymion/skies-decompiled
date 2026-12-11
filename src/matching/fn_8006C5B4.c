typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct BattleQueueCrewArchiveEntry {
    int kind;
    void *payload;
    char name[0x10];
    void *owner;
} BattleQueueCrewArchiveEntry;

typedef struct BattleQueueCrewArchiveNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} BattleQueueCrewArchiveNode;

typedef struct BattleQueueCrewArchiveGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
} BattleQueueCrewArchiveGlobals;

extern BattleQueueCrewArchiveEntry *battle_resource_registry;
extern void *task_layer4;
extern char battle_crew_archive_format[];
extern BattleQueueCrewArchiveGlobals battle_state;

extern int fn_8025EF88(char *left, char *right);
extern char *fn_8025F120(char *destination, char *source);
extern s8 battle_party_mask_code(void);
extern void fn_8025CB24(char *buffer, char *format, ...);
extern BattleQueueCrewArchiveNode *task_set_task(void *owner, void (*callback)(void));
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void battle_character_loader_task(void);

static inline void RegisterName(BattleQueueCrewArchiveEntry *entries, char *name, void *owner)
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

void battle_queue_crew_archive(void)
{
    char name[0x18];
    BattleQueueCrewArchiveNode *node;
    s8 id;

    battle_resource_registry->kind = -1;
    id = battle_party_mask_code();
    fn_8025CB24(name, battle_crew_archive_format, id);
    RegisterName(battle_resource_registry, name, 0);
    if (AcquireFlag()) {
        node = task_set_task(task_layer4, battle_character_loader_task);
        arena_allocate_filled(&node->payload_24, 0xAC, 0);
        *(BattleQueueCrewArchiveEntry **)(node->payload_24 + 0x4) = battle_resource_registry;
        node->payload_24[0xA8] = 0;
    }
}
