typedef signed short s16;
typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleLoaderReadRegistryFilesTaskEntry {
    s32 field_00;
    void *field_04;
    char field_08[0x10];
    void *field_18;
} BattleLoaderReadRegistryFilesTaskEntry;

typedef struct BattleLoaderReadRegistryFilesTaskWork {
    char pad_00[0x4];
    BattleLoaderReadRegistryFilesTaskEntry *entries_04;
    void *owner_08;
    char path_0C[0x80];
    s16 index_8C;
} BattleLoaderReadRegistryFilesTaskWork;

typedef struct BattleLoaderReadRegistryFilesTaskTask {
    char pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    char pad_1A[0xA];
    BattleLoaderReadRegistryFilesTaskWork *work_24;
} BattleLoaderReadRegistryFilesTaskTask;

extern char battle_character_loader_prefix[];
extern const char battle_loader_prefix_format;
/* "%s%s" */
extern const char battle_character_loader_format;
extern u8 battle_state[];

extern int battle_resource_id_format_name(s32 arg0, const char *arg1);
extern int battle_resource_unpack_file(void *arg0);
extern u8 battle_parse_save_command_name(const char *arg0, s32 *out);
extern int file_request_is_complete(void *owner);
extern void *file_request_take_result(void *owner);
extern void *file_request_queue_read(const char *path);
extern void fn_8025CB24(char *dst, const char *fmt, ...);
extern char *fn_8025F120(char *dst, const char *src);

/* Loader task callback (battle_start_resource_table_loader): loads each table entry's file from
   /BCHARA/ or /BEFF/ in turn, publishing the first 12 in battle_state,
   then releases the loader claim and ends the task. */
void battle_loader_read_registry_files_task(BattleLoaderReadRegistryFilesTaskTask *task) {
    BattleLoaderReadRegistryFilesTaskWork *work;

    work = task->work_24;
    /* 0: start, 1: request next entry, 2: wait for read, 4: finish. */
    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
    case 1:
        if (work->entries_04[work->index_8C].field_00 > 0) {
            s32 value;
            char part[0x20];
            char path[0x40];

            /* Sentinel id: use the entry's own name. */
            if (battle_resource_id_format_name(work->entries_04[work->index_8C].field_00, work->path_0C) == 0) {
                fn_8025F120(work->path_0C, work->entries_04[work->index_8C].field_08);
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
            /* index_8C is already incremented: arrays at +0x108 and +0x138. */
            if (work->index_8C - 1 < 0xC) {
                *(void **)(battle_state + 0x104 + (work->index_8C * 4)) =
                    (void *)battle_resource_unpack_file(work->entries_04[work->index_8C - 1].field_04);
                *(void **)(battle_state + 0x134 + (work->index_8C * 4)) =
                    work->entries_04[work->index_8C - 1].field_18;
            }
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
