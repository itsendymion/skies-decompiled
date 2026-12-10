typedef signed int s32;

extern void *model_load_tasks[16];
extern s32 model_loads_pending;

s32 model_load_background_flag(void)
{
    s32 index;

    for (index = 0; index < 16; index++) {
        if (model_load_tasks[index] != 0) {
            break;
        }
    }

    if (index >= 16) {
        model_loads_pending = 0;
    }
    return model_loads_pending;
}
