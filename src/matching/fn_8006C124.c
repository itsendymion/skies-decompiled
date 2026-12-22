typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCharacterLoaderTaskEntry {
    s32 count_00;
    void *data_04;
    char name_08[0x14];
} BattleCharacterLoaderTaskEntry;

typedef struct BattleCharacterLoaderTaskItem {
    u8 pad_00[4];
    u8 *pointer_04;
    u8 pad_08[8];
} BattleCharacterLoaderTaskItem;

typedef struct BattleCharacterLoaderTaskBlock {
    u8 pad_00[4];
    s16 count_04;
    u8 pad_06[2];
    BattleCharacterLoaderTaskItem items_08[1];
} BattleCharacterLoaderTaskBlock;

typedef struct BattleCharacterLoaderTaskLoader {
    u8 pad_00[4];
    BattleCharacterLoaderTaskEntry *entries_04;
    void *handle_08;
    char name_0C[0x80];
    s16 index_8C;
    u8 pad_8E[0x12];
    s16 cursor_A0;
    u8 pad_A2[2];
    u8 progress_A4[4];
    s8 mode_A8;
} BattleCharacterLoaderTaskLoader;

typedef struct BattleCharacterLoaderTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleCharacterLoaderTaskLoader *loader_24;
} BattleCharacterLoaderTaskTask;

typedef struct BattleCharacterLoaderTaskGlobals {
    u8 pad_00[0x68];
    BattleCharacterLoaderTaskTask *current_68;
    u32 flags_6C;
} BattleCharacterLoaderTaskGlobals;

extern BattleCharacterLoaderTaskGlobals battle_state;
extern char battle_character_loader_prefix[];
extern char battle_loader_prefix_format[7];
extern char battle_character_loader_format[5];

extern char *fn_8025F120(char *destination, const char *source);
extern u8 battle_parse_save_command_name(const char *name, s32 *value);
extern s32 fn_8025CB24(char *destination, const char *format, ...);
extern s32 file_exists_on_disc(const char *path);
extern u32 aram_cache_find_path(const char *name);
extern void *aram_cache_read_back(s32 index);
extern void *file_request_queue_read(const char *path);
extern s32 file_request_is_complete(void *handle);
extern void *file_request_take_result(void *handle);
extern s32 battle_resource_block_keys_unique(void *data);
extern s32 battle_archive_load_next_run(void *data, s16 *cursor, s32 count, void **out);
extern s32 battle_archive_load_next_few(void *data, u8 *progress, s16 *cursor, s32 count);
extern void battle_archive_load_entry_model(BattleCharacterLoaderTaskItem *item, s32 mode);
extern void arena_allocate_or_resize_list0(void *data, s32 size);
extern void arena_free_list0_clone(void *data);

static inline void relocate_block(BattleCharacterLoaderTaskBlock *block)
{
    BattleCharacterLoaderTaskItem *items;
    u32 base;
    s16 i;

    items = (BattleCharacterLoaderTaskItem *)((u32)block + 8);
    base = (u32)block;
    for (i = block->count_04 - 1; i >= 0; i--) {
        items[i].pointer_04 = (u8 *)(base + (u32)items[i].pointer_04);
        battle_archive_load_entry_model(&items[i], 0);
        /* Retail refreshes both pointers from callee-saved copies after the
           call (mr r4,r30; mr r6,r31): the source re-derives them here. */
        items = (BattleCharacterLoaderTaskItem *)((u32)block + 8);
        base = (u32)block;
    }
    arena_allocate_or_resize_list0(block, (s32)((u32)items[0].pointer_04 - (u32)block));
}

void battle_character_loader_task(BattleCharacterLoaderTaskTask *task)
{
    BattleCharacterLoaderTaskLoader *loader;
    BattleCharacterLoaderTaskEntry *entry;
    char path[0x48];
    char prefix[0x20];
    void *next;
    s32 value;
    u8 kind;
    s32 ready;
    u32 index;

    loader = task->loader_24;
    switch (task->state_19) {
    case 0:
        if (battle_state.current_68 == 0) {
            battle_state.current_68 = task;
        }
        task->state_19 = 1;
        /* fall through */
    case 1:
        entry = &loader->entries_04[loader->index_8C];
        if (entry->count_00 > 0) {
            fn_8025F120(loader->name_0C, entry->name_08);
            kind = battle_parse_save_command_name(loader->name_0C, &value);
            switch (kind) {
            case 0:
            default:
                fn_8025CB24(prefix, battle_character_loader_prefix);
                break;
            case 1:
                switch (value / 100000) {
                case 99:
                    fn_8025CB24(prefix, battle_character_loader_prefix);
                    break;
                default:
                    fn_8025CB24(prefix, battle_loader_prefix_format);
                    break;
                }
                break;
            case 2:
            case 3:
                fn_8025CB24(prefix, battle_loader_prefix_format);
                break;
            }
            fn_8025CB24(path, battle_character_loader_format, prefix, loader->name_0C);
            if (file_exists_on_disc(path) == 0) {
                loader->index_8C++;
            } else {
                if (loader->entries_04[loader->index_8C].data_04 == 0) {
                    index = aram_cache_find_path(loader->name_0C);
                    if (index != -1) {
                        loader->entries_04[loader->index_8C].data_04 = aram_cache_read_back(index);
                    }
                    if (loader->entries_04[loader->index_8C].data_04 == 0) {
                        loader->handle_08 = file_request_queue_read(path);
                    }
                }
                loader->index_8C++;
                task->state_19 = 2;
            }
        } else {
            task->state_19 = 5;
        }
        break;
    case 2:
        if (loader->handle_08 != 0) {
            ready = file_request_is_complete(loader->handle_08);
        } else {
            ready = 1;
        }
        if (ready != 0) {
            if (loader->entries_04[loader->index_8C - 1].data_04 == 0) {
                loader->entries_04[loader->index_8C - 1].data_04 = file_request_take_result(loader->handle_08);
            }
            if (battle_resource_block_keys_unique(loader->entries_04[loader->index_8C - 1].data_04) != 0) {
                if (loader->mode_A8 == 0) {
                    task->state_19 = 3;
                } else {
                    task->state_19 = 6;
                }
            } else {
                task->state_19 = 4;
            }
        }
        break;
    case 3:
        if (battle_archive_load_next_run(loader->entries_04[loader->index_8C - 1].data_04, &loader->cursor_A0, 10, &next) == 0) {
            loader->entries_04[loader->index_8C - 1].data_04 = next;
            arena_free_list0_clone(loader->entries_04[loader->index_8C - 1].data_04);
            loader->cursor_A0 = 0;
            task->state_19 = 1;
        } else {
            loader->entries_04[loader->index_8C - 1].data_04 = next;
        }
        break;
    case 4:
        if (battle_archive_load_next_few(loader->entries_04[loader->index_8C - 1].data_04, loader->progress_A4, &loader->cursor_A0, 10) == 0) {
            arena_free_list0_clone(loader->entries_04[loader->index_8C - 1].data_04);
            loader->cursor_A0 = 0;
            task->state_19 = 1;
        }
        break;
    case 6:
        relocate_block(loader->entries_04[loader->index_8C - 1].data_04);
        arena_free_list0_clone(loader->entries_04[loader->index_8C - 1].data_04);
        loader->cursor_A0 = 0;
        task->state_19 = 1;
        break;
    case 5:
        loader->index_8C = 0;
        task->state_19 = 7;
        break;
    case 7:
        battle_state.flags_6C &= ~0x80000000;
        if (battle_state.current_68 == task) {
            battle_state.current_68 = 0;
        }
        task->flags_18 |= 0x40;
        break;
    }
}
