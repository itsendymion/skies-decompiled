typedef signed short s16;
typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleLoaderFetchCharacterFilesTaskEntry {
    s32 field_00;
    void *field_04;
    char field_08[0x10];
    void *field_18;
} BattleLoaderFetchCharacterFilesTaskEntry;

typedef struct BattleLoaderFetchCharacterFilesTaskWork {
    char pad_00[0x4];
    BattleLoaderFetchCharacterFilesTaskEntry *entries_04;
    void *owner_08;
    char path_0C[0x80];
    s16 index_8C;
} BattleLoaderFetchCharacterFilesTaskWork;

typedef struct BattleLoaderFetchCharacterFilesTaskTask {
    char pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    char pad_1A[0xA];
    BattleLoaderFetchCharacterFilesTaskWork *work_24;
} BattleLoaderFetchCharacterFilesTaskTask;

extern char battle_character_loader_prefix[];
extern const char battle_loader_prefix_format;
extern const char battle_character_loader_format;
extern u8 battle_state[];

extern int battle_resource_id_format_name(s32 arg0, const char *arg1);
extern u8 battle_parse_save_command_name(const char *arg0, s32 *out);
extern int file_request_is_complete(void *owner);
extern void *file_request_take_result(void *owner);
extern void *file_request_queue_read(const char *path);
extern s32 aram_cache_find_path(const char *path);
extern void *aram_cache_read_back(s32 index);
extern void fn_8025CB24(char *dst, const char *fmt, ...);
extern char *fn_8025F120(char *dst, const char *src);

/* Loader task callback (battle_start_character_file_loader): like battle_loader_read_registry_files_task, but takes an entry
   from the ARAM resource table when present and does not publish to the
   battle_state arrays. */
void battle_loader_fetch_character_files_task(BattleLoaderFetchCharacterFilesTaskTask *task) {
    BattleLoaderFetchCharacterFilesTaskWork *work;

    work = task->work_24;
    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
    case 1:
        if (work->entries_04[work->index_8C].field_00 > 0) {
            s32 value;
            s32 resource_index;
            void *resource;
            char part[0x20];
            char path[0x40];

            if (battle_resource_id_format_name(work->entries_04[work->index_8C].field_00, work->path_0C) == 0) {
                fn_8025F120(work->path_0C, work->entries_04[work->index_8C].field_08);
            }

            resource_index = aram_cache_find_path(work->path_0C);
            /* resource_index != -1 */
            if ((u32)(resource_index + 0x10000) != 0xFFFF) {
                resource = aram_cache_read_back(resource_index);
                if (resource != 0) {
                    work->entries_04[work->index_8C].field_04 = resource;
                    work->index_8C++;
                    break;
                }
            }

            /* Inlined battle_resource_directory_prefix prefix selection. */
            switch (battle_parse_save_command_name(work->path_0C, &value)) {
            case 0:
            default:
                fn_8025CB24(part, battle_character_loader_prefix);
                break;
            case 1:
                switch (value / 100000) {
                case 99:
                    goto use_rodata;
                default:
                    goto use_small;
                }
            use_rodata:
                fn_8025CB24(part, battle_character_loader_prefix);
                break;
            use_small:
                fn_8025CB24(part, &battle_loader_prefix_format);
                break;
            case 2:
            case 3:
                fn_8025CB24(part, &battle_loader_prefix_format);
                break;
            }

            fn_8025CB24(path, &battle_character_loader_format, part, work->path_0C);
            work->owner_08 = file_request_queue_read(path);
            work->index_8C++;
            task->state_19 = 2;
        } else {
            task->state_19 = 4;
        }
        break;
    case 2:
        if (file_request_is_complete(work->owner_08) == 1) {
            work->entries_04[work->index_8C - 1].field_04 = file_request_take_result(work->owner_08);
            task->state_19 = 1;
        }
        break;
    case 4:
        *(u32 *)(battle_state + 0x6C) = *(u32 *)(battle_state + 0x6C) << 1 >> 1;
        /* Ends the task. */
        task->flags_18 |= 0x40;
        break;
    }
}
