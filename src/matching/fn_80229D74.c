typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn80229D74ModelOwner {
    u8 pad_00[0x20];
    void *model_20;
} Fn80229D74ModelOwner;

typedef struct Fn80229D74Resource {
    u8 pad_00[0x04];
    void *field_04;
} Fn80229D74Resource;

typedef struct Fn80229D74ArrayEntry {
    u8 pad_00[0x14];
    Fn80229D74Resource *resource_14;
    u8 pad_18[0x50];
} Fn80229D74ArrayEntry;

typedef struct Fn80229D74MainState {
    u8 pad_00[0x358];
    Fn80229D74Resource *list_358;
    Fn80229D74Resource *single_35c;
} Fn80229D74MainState;

extern Fn80229D74MainState *lbl_8034784C;

extern void fade_request_step_flag(void);
extern void arena_free_list0_clone(void *resource);
extern void task_run_scheduler_pass(void);
extern void texture_cache_release_list(void *model, int value);

void title_screen_teardown(void) {
    u16 i;

    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();

    if (lbl_8034784C->single_35c != 0) {
        texture_cache_release_list(
            ((Fn80229D74ModelOwner *)lbl_8034784C->single_35c->field_04)->model_20,
            1);
        arena_free_list0_clone(lbl_8034784C->single_35c);
        lbl_8034784C->single_35c = 0;
    }

    for (i = 0; i < 5; i++) {
        texture_cache_release_list(
            ((u8 *)(((Fn80229D74ArrayEntry *)lbl_8034784C->list_358->field_04)[i]
                        .resource_14->field_04)) + 8,
            1);
    }

    arena_free_list0_clone(lbl_8034784C->list_358);
    lbl_8034784C->list_358 = 0;

    fade_request_step_flag();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
    task_run_scheduler_pass();
}
