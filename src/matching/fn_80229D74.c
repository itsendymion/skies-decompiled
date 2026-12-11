typedef unsigned char u8;
typedef unsigned short u16;

typedef struct TitleScreenTeardownModelOwner {
    u8 pad_00[0x20];
    void *model_20;
} TitleScreenTeardownModelOwner;

typedef struct TitleScreenTeardownResource {
    u8 pad_00[0x04];
    void *field_04;
} TitleScreenTeardownResource;

typedef struct TitleScreenTeardownArrayEntry {
    u8 pad_00[0x14];
    TitleScreenTeardownResource *resource_14;
    u8 pad_18[0x50];
} TitleScreenTeardownArrayEntry;

typedef struct TitleScreenTeardownMainState {
    u8 pad_00[0x358];
    TitleScreenTeardownResource *list_358;
    TitleScreenTeardownResource *single_35c;
} TitleScreenTeardownMainState;

extern TitleScreenTeardownMainState *lbl_8034784C;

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
            ((TitleScreenTeardownModelOwner *)lbl_8034784C->single_35c->field_04)->model_20,
            1);
        arena_free_list0_clone(lbl_8034784C->single_35c);
        lbl_8034784C->single_35c = 0;
    }

    for (i = 0; i < 5; i++) {
        texture_cache_release_list(
            ((u8 *)(((TitleScreenTeardownArrayEntry *)lbl_8034784C->list_358->field_04)[i]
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
