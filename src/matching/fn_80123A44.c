typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn80123A44Inner {
    u32 kind_00;
    u8 pad_04[0x20];
    u32 value_24;
    u8 pad_28[0x10];
    u32 value_38;
    u8 pad_3c[0x10];
    f32 value_4c;
    f32 value_50;
    f32 value_54;
    f32 value_58;
} Fn80123A44Inner;

typedef struct Fn80123A44Subsystem {
    u8 pad_00[0x10];
    Fn80123A44Inner *inner_10;
} Fn80123A44Subsystem;

typedef struct Fn80123A44Data {
    u8 pad_000[0x1C8];
    Fn80123A44Subsystem *subsystem_1C8;
    u8 pad_1CC[0x40];
    u32 value_20C;
    u32 value_210;
    u8 pad_214[0x48];
    u32 value_25C;
    u8 pad_260[0x0C];
    u8 flag_26C;
} Fn80123A44Data;

typedef struct Fn80123A44Task {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn80123A44Data *data_24;
} Fn80123A44Task;

extern s32 lbl_803473AC;
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void ship_rope_trail_init(Fn80123A44Data *data);
extern void actor_script_state_create(Fn80123A44Task *task);
extern s32 actor_poll_sync_record(Fn80123A44Data *data);
extern void ship_rope_trail_reset(Fn80123A44Data *data);
extern void ship_rope_trail_step(Fn80123A44Data *data);
extern void actor_script_state_free(Fn80123A44Data *data);
extern void arena_free_list0(void *resource);
extern void route_task_release(Fn80123A44Task *task);

void ship_route_resource_task(Fn80123A44Task *task)
{
    Fn80123A44Data *data = task->data_24;
    Fn80123A44Inner *inner;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        data->value_25C = (u32)arena_allocate_counted_list0(1, 0x744);
        ship_rope_trail_init(data);
        lbl_803473AC = 0;
        data->flag_26C = 1;
        actor_script_state_create(task);
        inner = data->subsystem_1C8->inner_10;
        if (inner->kind_00 < 0x16) {
            task->state_19 = 4;
            break;
        }
        data->value_20C = inner->value_24;
        data->value_210 = data->subsystem_1C8->inner_10->value_38;
        task->state_19 = 1;
    case 1:
        task->state_19 = 2;
        break;
    case 2:
        if (lbl_803473AC == 1) {
            task->state_19 = 0x96;
            ship_rope_trail_reset(data);
            lbl_803473AC = 0;
        }
        switch (actor_poll_sync_record(data)) {
        case 1:
            ship_rope_trail_reset(data);
            break;
        case 2:
            task->state_19 = 1;
            break;
        }
        ship_rope_trail_step(data);
        break;
    case 3:
    case 0xFF:
        actor_script_state_free(data);
        if (data->value_25C != 0) {
            arena_free_list0((void *)data->value_25C);
            data->value_25C = 0;
        }
        route_task_release(task);
        break;
    case 4: {
        Fn80123A44Subsystem *subsystem = data->subsystem_1C8;
        Fn80123A44Inner *inner4 = subsystem->inner_10;

        if (inner4->kind_00 < 0x16) {
            break;
        }
        task->state_19 = 1;
        data->value_20C = data->subsystem_1C8->inner_10->value_24;
        data->value_210 = data->subsystem_1C8->inner_10->value_38;
        inner4->value_4c = 0.06f;
        inner4->value_50 = 0.0f;
        inner4->value_54 = 0.75f;
        inner4->value_58 = 1.0f;
        break;
    }
    case 0x96:
        lbl_803473AC = 0;
        ship_rope_trail_reset(data);
        ship_rope_trail_step(data);
        if (actor_poll_sync_record(data) == 2) {
            task->state_19 = 1;
        }
        break;
    case 0x97:
        if (lbl_803473AC == 0) {
            task->state_19 = 2;
        }
        lbl_803473AC = 0;
        ship_rope_trail_reset(data);
        ship_rope_trail_step(data);
        if (actor_poll_sync_record(data) == 2) {
            task->state_19 = 1;
        }
        break;
    default:
        break;
    }
}
