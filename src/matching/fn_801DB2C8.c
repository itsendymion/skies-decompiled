typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ModelLoadBackgroundTaskResource {
    u8 data_00[0x10];
    u32 tableOffset_10;
} ModelLoadBackgroundTaskResource;

typedef struct ModelLoadBackgroundTaskState {
    void *operation_00;
    char *name_04;
    ModelLoadBackgroundTaskResource *resource_08;
    s32 scanIndex_0C;
    s32 cancel_10;
    s32 status_14;
    s32 completion_18;
    u16 value_1C;
} ModelLoadBackgroundTaskState;

typedef struct ModelLoadBackgroundTaskTask {
    u8 data_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 data_1A[0xA];
    ModelLoadBackgroundTaskState *work_24;
} ModelLoadBackgroundTaskTask;

extern ModelLoadBackgroundTaskTask *model_load_tasks[16];
extern s32 model_loads_pending;
extern char model_load_background_message[];

extern void *file_request_queue_read(char *name);
extern s32 file_request_is_complete(void *operation);
extern ModelLoadBackgroundTaskResource *file_request_take_result(void *operation);
extern void file_request_cancel_owner(void *operation);
extern s32 texture_cache_register_archive_texture(s32 index, ModelLoadBackgroundTaskResource *resource);
extern void *arena_resize_any_list(void *value, u32 size);
extern void model_load_relocate_mld(void *resource);
extern void field_data_publish_memory(void *resource, char *name, u16 value);
extern void texture_cache_release_archive(void *resource, s32 value);
extern void arena_free_list0_clone(void *resource);
extern void debug_print_compiled_out(char *message, ...);

void model_load_background_task(ModelLoadBackgroundTaskTask *task)
{
    ModelLoadBackgroundTaskState *work = task->work_24;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        work->operation_00 = file_request_queue_read(work->name_04);
        task->state_19 = 1;
        break;

    case 1:
        if (file_request_is_complete(work->operation_00) == 1) {
            work->resource_08 = file_request_take_result(work->operation_00);
            work->operation_00 = 0;
            task->state_19 = 2;
        }
        break;

    case 2:
    {
        s32 scanIndex = work->scanIndex_0C;
        s32 scannedSize = 0;

        while (scannedSize < 0x100000) {
            s32 size = texture_cache_register_archive_texture(scanIndex, work->resource_08);

            if (size == 0) {
                u32 tableOffset = work->resource_08->tableOffset_10;
                u32 entriesSize =
                    *(u32 *)(tableOffset + (u32)work->resource_08) * 0x2C;

                tableOffset = entriesSize + tableOffset;
                work->resource_08 =
                    arena_resize_any_list(work->resource_08, tableOffset + 4);
                model_load_relocate_mld(work->resource_08);
                model_loads_pending = 0;
                if (work->completion_18 == 0) {
                    work->status_14 = 1;
                    task->state_19 = 4;
                } else {
                    task->state_19 = 3;
                }
                break;
            }

            scannedSize += size;
            scanIndex++;
        }
        work->scanIndex_0C = scanIndex;
        break;
    }

    case 3:
        field_data_publish_memory(work->resource_08, work->name_04, work->value_1C);
        work->status_14 = 1;
        task->state_19 = 4;
        break;

    case 4:
        if (work->cancel_10 == 1) {
            task->state_19 = 5;
        } else if (work->resource_08 == 0) {
            task->state_19 = 0xFF;
        }
        break;

    case 5:
        if (work->resource_08 != 0) {
            texture_cache_release_archive(work->resource_08, 0);
        }
        if (work->resource_08 != 0) {
            arena_free_list0_clone(work->resource_08);
        }
        task->state_19 = 0xFF;
        break;

    case 0xFF:
    {
        s32 index;

        for (index = 0; index < 16; index++) {
            if (model_load_tasks[index] == task) {
                model_load_tasks[index] = 0;
                break;
            }
        }
        if (index >= 16) {
            debug_print_compiled_out(model_load_background_message);
        }
        if (work->operation_00 != 0) {
            file_request_cancel_owner(work->operation_00);
        }
        task->flags_18 |= 0x40;
        break;
    }
    }
}
