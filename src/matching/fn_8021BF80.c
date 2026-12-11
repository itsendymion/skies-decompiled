typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct StatusWindowSpawnDigitTasksTask {
    u8 pad_00[0x24];
    void *payload_24;
} StatusWindowSpawnDigitTasksTask;

typedef struct StatusWindowSpawnDigitTasksOwner {
    u8 pad_000[0x1F4];
    StatusWindowSpawnDigitTasksTask *tasks_1F4;
} StatusWindowSpawnDigitTasksOwner;

typedef struct StatusWindowSpawnDigitTasksDigit {
    StatusWindowSpawnDigitTasksOwner *owner_00;
    void *resource_04;
    s32 text_08;
    u8 pad_0C[0x3C];
    f32 scale_48;
    u8 pad_4C[6];
    s16 digit_52;
    s16 index_54;
    u8 pad_56[8];
    s16 kind_5E;
} StatusWindowSpawnDigitTasksDigit;

extern void *texture_name_prefixes[];

extern void *window_effect_task_by_index(s16 index);
extern StatusWindowSpawnDigitTasksTask *task_create_after_parent(StatusWindowSpawnDigitTasksTask *parent, void *callback);
extern void *arena_allocate_tracked(s32 size);
extern void *memset(void *destination, int value, unsigned long size);
extern int status_window_find_texture_by_prefix(void *resource, const signed char *name);

void status_window_spawn_digit_tasks(StatusWindowSpawnDigitTasksOwner *owner, void *resource, s32 value, s16 count, s16 kind, f32 scale)
{
    StatusWindowSpawnDigitTasksTask *task;
    StatusWindowSpawnDigitTasksDigit *digit;
    s32 divisor;
    s16 power;
    s32 i;
    s32 j;
    s32 quotient;

    power = count - 1;
    divisor = 1;
    for (i = 0; i < count; i++) {
        task = task_create_after_parent(owner->tasks_1F4, window_effect_task_by_index(3));
        task->payload_24 = arena_allocate_tracked(0x60);
        memset(task->payload_24, 0, 0x60);
        digit = task->payload_24;
        digit->owner_00 = owner;
        digit->resource_04 = resource;
        digit->text_08 = status_window_find_texture_by_prefix(resource, texture_name_prefixes[1]);
        for (j = 0; j < power; j++) {
            divisor *= 10;
        }
        quotient = value / divisor;
        power--;
        digit->digit_52 = quotient;
        digit->index_54 = i;
        digit->kind_5E = kind;
        value -= quotient * divisor;
        divisor = 1;
        digit->scale_48 = scale;
    }
}
