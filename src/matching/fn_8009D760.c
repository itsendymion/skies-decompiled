typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct fn_8009D760_payload fn_8009D760_payload;
typedef struct fn_8009D760_task fn_8009D760_task;
typedef struct fn_8009D760_owner fn_8009D760_owner;

struct fn_8009D760_payload {
    char pad_000[0x14];
    s32 index_014;
    s32 count_018;
    char pad_01C[0x10];
    s32 copied_02C;
    s32 unk_030;
    s32 unk_034;
    char pad_038[0xE4 - 0x38];
    s32 copied_0E4;
    char pad_0E8[0x178 - 0xE8];
    u16 field_178;
    u16 field_17A;
    char pad_17C[0x1BC - 0x17C];
    s32 field_1BC;
    char pad_1C0[0x1C8 - 0x1C0];
    void *parent_1C8;
    char pad_1CC[0x1D8 - 0x1CC];
    s32 field_1D8;
    char pad_1DC[0x25C - 0x1DC];
    s32 field_25C;
    s32 field_260;
    s32 field_264;
    s32 field_268;
};

struct fn_8009D760_task {
    char pad_000[0x04];
    fn_8009D760_task *prev_004;
    char pad_008[0x0C - 0x08];
    fn_8009D760_task *parent_00C;
    char pad_010[0x18 - 0x10];
    u8 flags_018;
    char pad_019[0x24 - 0x19];
    fn_8009D760_payload *payload_024;
    char pad_028[0x40 - 0x28];
    fn_8009D760_payload payload_040;
};

struct fn_8009D760_owner {
    char pad_000[0x04];
    fn_8009D760_task *field_004;
    char pad_008[0x0C - 0x08];
    fn_8009D760_task *head_00C;
    char pad_010[0x24 - 0x10];
    fn_8009D760_payload *payload_024;
};

typedef struct fn_8009D760_context {
    char pad_000[0x04];
    s32 field_004;
    char pad_008[0x38 - 0x08];
    fn_8009D760_task *field_038;
} fn_8009D760_context;

extern char lbl_802B0EE8[];

extern void debug_print_compiled_out(char *format, ...);
extern fn_8009D760_task *task_create_payload_after_parent(void *allocator, void *kind, s32 size);

/* Allocates a 0x270-byte child task under `owner`, links it as the owner's
 * first child and initialises its inline payload from `context` and the
 * owner's payload. Used to spawn particle/effect child tasks. */
fn_8009D760_task *effect_child_spawn(fn_8009D760_owner *owner, void *kind, u16 arg2, fn_8009D760_context *context) {
    fn_8009D760_task *task;
    fn_8009D760_task *prev;
    fn_8009D760_payload *payload;
    fn_8009D760_payload *owner_payload;
    s32 zero;

    task = task_create_payload_after_parent(owner, kind, 0x270);
    if (task == 0) {
        /* "Effect: Particle task make failed."; empty diagnostic, the task is
         * dereferenced below before the null test. */
        debug_print_compiled_out(lbl_802B0EE8);
    }

    task->flags_018 |= 1;
    task->payload_024 = &task->payload_040;

    if (task != 0) {
        /* +0x04 links siblings; +0x0C is the first child (in a parent) or the
         * back link to the parent/previous sibling (in a child). */
        owner->field_004 = task->prev_004;
        task->prev_004 = owner->head_00C;
        owner->head_00C = task;
        task->parent_00C = (fn_8009D760_task *)owner;
        prev = task->prev_004;
        if (prev != 0) {
            prev->parent_00C = task;
        }

        payload = task->payload_024;
        payload->parent_1C8 = context;
        if (context->field_038 == 0) {
            context->field_038 = task;
        }

        zero = 0;
        payload->field_1D8 = zero;
        payload->field_268 = zero;
        payload->field_264 = zero;
        payload->field_260 = zero;
        payload->field_25C = zero;
        payload->index_014 = -1;
        payload->count_018 = zero;
        payload->unk_030 = 8;
        payload->unk_034 = 6;
        payload->field_178 = arg2;
        payload->field_17A = context->field_004;
        payload->field_1BC = zero;

        owner_payload = owner->payload_024;
        task->payload_024->copied_0E4 = owner_payload->copied_0E4;
        owner_payload = owner->payload_024;
        task->payload_024->copied_02C = owner_payload->copied_02C;
    }

    return task;
}
