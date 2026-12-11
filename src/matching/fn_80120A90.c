typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;

typedef struct SbTama00RouteTaskTask SbTama00RouteTaskTask;
typedef struct SbTama00RouteTaskOwner SbTama00RouteTaskOwner;
typedef struct SbTama00RouteTaskData SbTama00RouteTaskData;
typedef struct SbTama00RouteTaskSub SbTama00RouteTaskSub;

struct SbTama00RouteTaskTask {
    u8 pad_00[0x18]; u8 flags_18; u8 state_19; u8 pad_1A; u8 timer_1B;
    u8 pad_1C[0x24 - 0x1C]; SbTama00RouteTaskOwner *owner_24;
};
struct SbTama00RouteTaskSub { u8 pad_00[0x1A0]; u32 field_1A0; };
struct SbTama00RouteTaskOwner {
    u8 pad_000[0x1D8]; SbTama00RouteTaskSub *sub_1D8;
    u8 pad_1DC[0x1EC - 0x1DC]; s8 byte_1EC;
    u8 pad_1ED[0x1F1 - 0x1ED]; s8 byte_1F1;
    u8 pad_1F2[0x1FA - 0x1F2]; s8 byte_1FA; s8 byte_1FB;
    u8 pad_1FC[0x25C - 0x1FC]; SbTama00RouteTaskData *data_25C;
    u8 pad_260[0x26C - 0x260]; u8 byte_26C;
};
struct SbTama00RouteTaskData {
    u32 flags_00; u8 pad_04[0x0C - 0x04]; s32 value_0C;
    u8 pad_10[0x70 - 0x10]; SbTama00RouteTaskOwner *owner_70;
};

extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void actor_script_state_create(SbTama00RouteTaskTask *task);
extern void script_handler_install(SbTama00RouteTaskOwner *owner, s32 id, void *callback);
extern s32 script_actor_step(SbTama00RouteTaskOwner *owner);
extern void actor_script_state_free(SbTama00RouteTaskOwner *owner);
extern void ship_shot_transition_task(SbTama00RouteTaskOwner *owner);
extern int ship_shot_tama00_callback_true(void);
extern void *memset(void *dst, int value, unsigned int size);

void sb_tama00_route_task(SbTama00RouteTaskTask *task)
{
    SbTama00RouteTaskOwner *owner = task->owner_24;
    SbTama00RouteTaskData *data = owner->data_25C;
    s32 state;
    if ((task->flags_18 & 0x20) != 0) task->state_19 = 0xFF;
    state = task->state_19;
    switch (state) {
    case 0:
        task->timer_1B = 0xFA;
        owner->byte_26C = 1;
        data = arena_allocate_counted_list0(1, 0x7C);
        memset(data, 0, 0x7C);
        owner->data_25C = data;
        owner->byte_1FA = 0;
        actor_script_state_create(task);
        script_handler_install(owner, 0, ship_shot_tama00_callback_true);
        script_handler_install(owner, 0x0D, ship_shot_tama00_callback_true);
        owner->sub_1D8->field_1A0 = 0;
        task->state_19 = 1;
        break;
    case 1:
        script_actor_step(owner);
        if (owner->byte_1FB == 1) { memset(data, 0, 0x7C); owner->byte_1FB = 0; }
        if (owner->byte_1EC != 0) {
            owner->byte_1FA = 1; task->state_19 = 2; data->value_0C = owner->byte_1F1;
        }
        break;
    case 2:
        if (owner->byte_1FA == 1) { data->owner_70 = owner; owner->byte_1FA = 0; }
        script_actor_step(owner); ship_shot_transition_task(owner);
        if ((data->flags_00 & 0x80000000) != 0) {
            owner->byte_1EC = 0; owner->byte_1FB = 1; task->state_19 = 1;
        }
        break;
    case 0xFE:
        break;
    case 0xFF:
        if (owner->data_25C != 0) { arena_free_list0(owner->data_25C); owner->data_25C = 0; }
        actor_script_state_free(owner); task->flags_18 |= 0x40; break;
    default: break;
    }
}
