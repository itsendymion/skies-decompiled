typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn8022B0B8Descriptor {
    u8 pad_00[0x04];
    s32 field_04;
    s32 field_08;
} Fn8022B0B8Descriptor;

typedef struct Fn8022B0B8ModelOwner {
    u8 pad_00[0x20];
    void* model_20;
} Fn8022B0B8ModelOwner;

typedef struct Fn8022B0B8Resource {
    u8 pad_00[0x04];
    Fn8022B0B8ModelOwner* owner_04;
} Fn8022B0B8Resource;

extern Fn8022B0B8Resource* lbl_80347854;

extern void fade_request_step_flag(void);
extern void arena_free_list0_clone(void* resource);
extern void task_run_scheduler_pass(void);
extern void texture_cache_release_list(void* model, s32 value);

/* Storage state 7 (card fine on the first poll): release the storage
 * model, retire the fade task, and apply the result override (+0x04). */
void storage_state7_release_and_apply(Fn8022B0B8Descriptor* descriptor) {
    Fn8022B0B8Resource* resource = lbl_80347854;

    if (resource != 0) {
        texture_cache_release_list(resource->owner_04->model_20, 1);
        arena_free_list0_clone(lbl_80347854);
        lbl_80347854 = 0;
    }

    fade_request_step_flag();
    task_run_scheduler_pass();
    task_run_scheduler_pass();

    if (descriptor->field_04 != -1) { /* -1 = no override */
        descriptor->field_08 = descriptor->field_04;
    }
}
