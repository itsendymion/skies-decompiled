typedef signed int s32;
typedef unsigned char u8;

typedef struct StorageState7ReleaseAndApplyDescriptor {
    u8 pad_00[0x04];
    s32 field_04;
    s32 field_08;
} StorageState7ReleaseAndApplyDescriptor;

typedef struct StorageState7ReleaseAndApplyModelOwner {
    u8 pad_00[0x20];
    void* model_20;
} StorageState7ReleaseAndApplyModelOwner;

typedef struct StorageState7ReleaseAndApplyResource {
    u8 pad_00[0x04];
    StorageState7ReleaseAndApplyModelOwner* owner_04;
} StorageState7ReleaseAndApplyResource;

extern StorageState7ReleaseAndApplyResource* boot_screen_model;

extern void fade_request_step_flag(void);
extern void arena_free_list0_clone(void* resource);
extern void task_run_scheduler_pass(void);
extern void texture_cache_release_list(void* model, s32 value);

/* Storage state 7 (card fine on the first poll): release the storage
 * model, retire the fade task, and apply the result override (+0x04). */
void storage_state7_release_and_apply(StorageState7ReleaseAndApplyDescriptor* descriptor) {
    StorageState7ReleaseAndApplyResource* resource = boot_screen_model;

    if (resource != 0) {
        texture_cache_release_list(resource->owner_04->model_20, 1);
        arena_free_list0_clone(boot_screen_model);
        boot_screen_model = 0;
    }

    fade_request_step_flag();
    task_run_scheduler_pass();
    task_run_scheduler_pass();

    if (descriptor->field_04 != -1) { /* -1 = no override */
        descriptor->field_08 = descriptor->field_04;
    }
}
