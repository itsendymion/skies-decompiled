typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStageLightStartTaskDescriptor {
    char pad_00[0x19];
    s8 field_19;
    char pad_1A[0x0A];
    void *payload;
} BattleStageLightStartTaskDescriptor;

typedef struct BattleStageLightStartTaskEntry {
    char pad_00[0x64];
} BattleStageLightStartTaskEntry;

typedef struct BattleStageLightStartTaskPayload {
    char pad_00[0x28];
    BattleStageLightStartTaskEntry copy;
    void *field_8C;
} BattleStageLightStartTaskPayload;

extern void *task_layer4;
extern void (*stage_light_task_callbacks[])(void *);

void *memset(void *dest, s32 value, unsigned long count);
void *arena_allocate_tracked(s32 size);
BattleStageLightStartTaskDescriptor *task_set_task(void *arg0, void (*arg1)(void *));
int arena_allocate_filled(void *out, s32 size, u8 value);

s32 battle_stage_light_start_task(s32 arg0, BattleStageLightStartTaskDescriptor **out, BattleStageLightStartTaskEntry *entry, void *arg3) {
    s32 type;
    s8 callback_index;
    BattleStageLightStartTaskDescriptor *descriptor;
    BattleStageLightStartTaskPayload *payload;

    type = (s16)arg0;
    switch (type) {
    case 0:
        callback_index = 0;
        break;
    case 1:
        callback_index = 1;
        break;
    case 2:
        callback_index = 2;
        break;
    case 3:
        callback_index = 3;
        break;
    default:
        return 0;
    }

    *out = task_set_task(task_layer4, stage_light_task_callbacks[(u8)callback_index]);
    descriptor = *out;
    descriptor->payload = arena_allocate_tracked(0x90);
    memset(descriptor->payload, 0, 0x90);

    if (entry != 0) {
        payload = descriptor->payload;
        payload->copy = *entry;
        descriptor->field_19 = 1;
    }

    switch (type) {
    case 0:
    case 1:
        payload = descriptor->payload;
        arena_allocate_filled(&payload->field_8C, 3, 0);
        break;
    default:
        payload = descriptor->payload;
        payload->field_8C = 0;
        break;
    }

    return 1;
}
