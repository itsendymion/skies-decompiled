typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Fn800B2588Task Fn800B2588Task;
typedef struct Fn800B2588Owner Fn800B2588Owner;
typedef struct Fn800B2588ClockHolder Fn800B2588ClockHolder;
typedef struct Fn800B2588Clock Fn800B2588Clock;
typedef struct Fn800B2588Sub Fn800B2588Sub;
typedef struct Fn800B2588Target Fn800B2588Target;
typedef struct Fn800B2588Node Fn800B2588Node;
typedef struct Fn800B2588Data Fn800B2588Data;

struct Fn800B2588Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 timer_1B;
    u8 pad_1C[0x24 - 0x1C];
    Fn800B2588Owner *owner_24;
};

struct Fn800B2588Clock {
    u32 frame_00;
    s32 identifier_04;
    void *source_08;
    u32 red_0C;
    u32 green_10;
    u32 blue_14;
    u32 field_18;
    s32 field_1C;
};

struct Fn800B2588ClockHolder {
    u8 pad_00[0x10];
    Fn800B2588Clock *clock_10;
};

struct Fn800B2588Sub {
    u8 pad_000[0x1A0];
    u32 field_1A0;
};

struct Fn800B2588Owner {
    u8 pad_000[0x1C8];
    Fn800B2588ClockHolder *clock_holder_1C8;
    u8 pad_1CC[0x1D8 - 0x1CC];
    Fn800B2588Sub *sub_1D8;
    u8 pad_1DC[0x1FB - 0x1DC];
    u8 flag_1FB;
    u8 pad_1FC[0x26C - 0x1FC];
    u8 byte_26C;
};

struct Fn800B2588Target {
    u32 flags_00;
    u8 pad_04[0x74];
    u32 color_78;
};

struct Fn800B2588Data {
    void *record_00;
    void *source_04;
    s32 mode_08;
    u8 pad_0C[0x9C];
    u32 field_A8;
    s32 field_AC;
};

struct Fn800B2588Node {
    u8 pad_00[0x24];
    Fn800B2588Data *data_24;
};

typedef struct Fn800B2588Timing {
    u8 pad_00[4];
    s32 phase_04;
    u8 pad_08[8];
} Fn800B2588Timing;

extern Fn800B2588Timing party_route;

extern void actor_script_state_create(Fn800B2588Task *task);
extern void script_handler_install(Fn800B2588Owner *owner, s32 id, void *callback);
extern void script_actor_step(Fn800B2588Owner *owner);
extern void actor_script_state_free(Fn800B2588Owner *owner);
extern void route_task_release(Fn800B2588Task *task);
extern s32 effect_callback0_empty(void);
extern s32 particle_emitter_callback13(void);
extern void *field_record_spawned_object(s32 identifier);
extern u8 *actor_find_by_id(u16 identifier);
extern Fn800B2588Node *task_create_payload_after_parent(Fn800B2588Task *task, void *callback, s32 size);
extern void radial_mesh_spread_task(void);

void radial_ring_tint_task(Fn800B2588Task *task) {
    Fn800B2588Clock *clock;
    Fn800B2588Owner *owner;

    owner = task->owner_24;
    clock = owner->clock_holder_1C8->clock_10;
    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xFF;
    }

    switch (task->state_19) {
    case 0:
        if (owner->clock_holder_1C8->clock_10->frame_00 < 8) {
            task->state_19 = 4;
            break;
        }
        task->timer_1B = 0xFA;
        owner->byte_26C = 1;
        actor_script_state_create(task);
        script_handler_install(owner, 0, effect_callback0_empty);
        script_handler_install(owner, 0x0D, particle_emitter_callback13);
        if (owner->sub_1D8 != 0) {
            owner->sub_1D8->field_1A0 = 0;
        }
        task->state_19 = 1;
    case 1: {
        s32 blocked = 0;

        if (party_route.phase_04 >= 500 && party_route.phase_04 < 600) {
            blocked = 1;
        }
        /* The retail build normalizes the range flag before testing it. */
        blocked = blocked != 0;
        if (blocked) {
            break;
        }
        script_actor_step(owner);
        break;
    }
    case 2: {
        s32 identifier;
        void *record;
        Fn800B2588Target *target;
        u8 color[4];
        void *source;
        Fn800B2588Node *node;

        script_actor_step(owner);
        identifier = clock->identifier_04;
        record = field_record_spawned_object(identifier);
        target = *(Fn800B2588Target **)(actor_find_by_id(identifier) + 0x268);
        color[0] = 0xFF;
        color[1] = clock->red_0C;
        color[2] = clock->green_10;
        color[3] = clock->blue_14;
        source = clock->source_08;
        if (target != 0) {
            target->color_78 = *(u32 *)color;
            target->flags_00 |= 0x200;
        }
        node = task_create_payload_after_parent(task, radial_mesh_spread_task, 0xB0);
        if (node != 0) {
            node->data_24 = (Fn800B2588Data *)((u8 *)node + 0x40);
            node->data_24->record_00 = record;
            node->data_24->source_04 = source;
            node->data_24->mode_08 = 3;
            node->data_24->field_A8 = clock->field_18;
            node->data_24->field_AC = clock->field_1C;
            if (node->data_24->field_AC == 0) {
                node->data_24->field_AC = 0xD;
            }
        }
        task->owner_24->flag_1FB = 1;
        task->state_19 = 1;
        break;
    }
    case 3:
    case 0xFF:
        actor_script_state_free(owner);
        route_task_release(task);
        break;
    case 4:
        if (owner->clock_holder_1C8->clock_10->frame_00 >= 8) {
            task->state_19 = 0;
        }
        break;
    case 0xFE:
        break;
    default:
        break;
    }
}
