typedef signed int s32;

extern void *model_load_tasks[16];
extern void task_release(void *object);

void model_load_end_background_tasks(void)
{
    s32 i;
    for (i = 0; i < 16; i++) {
        if (model_load_tasks[i] != 0) {
            task_release(model_load_tasks[i]);
        }
    }
}
