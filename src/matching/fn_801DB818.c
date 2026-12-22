typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ModelLoadStartBackgroundState {
    void *operation_00;
    char *name_04;
    void *resource_08;
    s32 scanIndex_0C;
    s32 cancel_10;
    s32 status_14;
    void *completion_18;
    u8 data_1C[0x4];
} ModelLoadStartBackgroundState;

typedef struct ModelLoadStartBackgroundTask {
    u8 data_00[0x24];
    ModelLoadStartBackgroundState *state_24;
} ModelLoadStartBackgroundTask;

extern ModelLoadStartBackgroundTask *model_load_tasks[16];
extern s32 model_loads_pending;
extern char model_load_start_background_message1[];
extern char model_load_start_background_message2[];

extern void model_load_background_task(ModelLoadStartBackgroundTask *task);
extern void debug_print_compiled_out(char *message, ...);
extern ModelLoadStartBackgroundTask *task_create_after_parent(
    void *owner, void (*callback)(ModelLoadStartBackgroundTask *));
extern void *arena_allocate_counted_flagged_list0(u32 alignment, u32 size);
extern u32 strlen(const char *text);
extern char *fn_8025F120(char *destination, const char *source);

ModelLoadStartBackgroundTask *model_load_start_background(void *owner, char *name)
{
    ModelLoadStartBackgroundTask *task;
    s32 index;

    for (index = 0; index < 16; index++) {
        if (model_load_tasks[index] == 0) {
            break;
        }
    }

    if (index >= 16) {
        debug_print_compiled_out(model_load_start_background_message1);
    }

    task = task_create_after_parent(owner, model_load_background_task);
    model_load_tasks[index] = task;
    task->state_24 = arena_allocate_counted_flagged_list0(1, strlen(name) + 0x29);
    if (task->state_24 == 0) {
        debug_print_compiled_out(model_load_start_background_message2);
    }

    task->state_24->name_04 = (char *)task->state_24 + 0x20;
    fn_8025F120(task->state_24->name_04, name);
    task->state_24->operation_00 = 0;
    task->state_24->cancel_10 = 0;
    task->state_24->status_14 = 0;
    task->state_24->completion_18 = 0;
    model_loads_pending++;
    return task;
}
