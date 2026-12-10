typedef signed int s32;
typedef unsigned int u32;
typedef signed char s8;
typedef unsigned char u8;

typedef struct Fn8011CC74Task Fn8011CC74Task;
typedef struct Fn8011CC74Owner Fn8011CC74Owner;
typedef struct Fn8011CC74ClockHolder Fn8011CC74ClockHolder;
typedef struct Fn8011CC74Clock Fn8011CC74Clock;
typedef struct Fn8011CC74Data Fn8011CC74Data;
typedef struct Fn8011CC74Node Fn8011CC74Node;
typedef struct Fn8011CC74Sub Fn8011CC74Sub;

struct Fn8011CC74Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A;
    u8 timer_1B;
    u8 pad_1C[0x24 - 0x1C];
    Fn8011CC74Owner *owner_24;
};

struct Fn8011CC74Clock {
    u32 frame_00;
};

struct Fn8011CC74ClockHolder {
    u8 pad_00[0x10];
    Fn8011CC74Clock *clock_10;
};

struct Fn8011CC74Sub {
    u8 pad_000[0x1A0];
    u32 field_1A0;
};

struct Fn8011CC74Owner {
    u8 pad_000[0x1C8];
    Fn8011CC74ClockHolder *clock_holder_1C8;
    u8 pad_1CC[0x1D8 - 0x1CC];
    Fn8011CC74Sub *sub_1D8;
    u8 pad_1DC[0x1FA - 0x1DC];
    s8 byte_1FA;
    u8 pad_1FB[0x25C - 0x1FB];
    Fn8011CC74Data *data_25C;
    u8 pad_260[0x264 - 0x260];
    Fn8011CC74Node *node_264;
    u8 pad_268[0x26C - 0x268];
    u8 byte_26C;
};

struct Fn8011CC74Data {
    u32 field_00;
    u32 field_04;
    u8 pad_08[0x90 - 0x08];
};

struct Fn8011CC74Node {
    u8 pad_00[0x24];
    Fn8011CC74Data *data_24;
    Fn8011CC74Owner *owner_28;
    Fn8011CC74Task *task_2C;
};

extern void *task_layer6;

extern Fn8011CC74Data *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern void actor_script_state_create(Fn8011CC74Task *task);
extern void script_handler_install(Fn8011CC74Owner *owner, s32 id, void *callback);
extern void script_actor_step(Fn8011CC74Owner *owner);
extern void actor_script_state_free(Fn8011CC74Owner *owner);
extern void screen_effect_snapshot_params(Fn8011CC74Owner *owner, Fn8011CC74Data *data);
extern Fn8011CC74Node *task_create_payload_after_parent(void *allocator, void *callback, s32 size);
extern s32 screen_fx1_callback0_stub(void);
extern s32 screen_fx1_callback13_stub(void);
extern s32 screen_fx1_overlay_step(void);

/* "Eff_ScreenFX1" handler (route-script table lbl_802E2888, entry 122):
   waits for owner clock frame 0x17, allocates the 0x90-byte render record,
   starts the full-screen overlay draw task screen_fx1_overlay_step when the owner's
   latch is set, and frees everything in state 0xFF. */
void screen_fx1_handler(Fn8011CC74Task *task) {
    Fn8011CC74Owner *owner;
    Fn8011CC74Data *data;
    Fn8011CC74Node *node;
    s32 state;

    owner = task->owner_24;
    data = owner->data_25C;

    if ((task->flags_18 & 0x20) != 0) {
        task->state_19 = 0xFF;
    }

    state = task->state_19;
    switch (state) {
    case 4: /* wait for the owner clock */
        if (owner != 0) {
            if (owner->clock_holder_1C8->clock_10->frame_00 >= 0x17U) {
                task->state_19 = 0;
            }
        }
        break;
    case 0:
        task->timer_1B = 0xFA;
        owner->byte_26C = 1;
        if (owner->clock_holder_1C8->clock_10->frame_00 < 0x17U) { /* too early: wait in state 4 */
            task->state_19 = 4;
            break;
        }
        owner->data_25C = arena_allocate_counted_list0(1, 0x90); /* result not null-checked */
        owner->byte_1FA = 0;
        actor_script_state_create(task); /* script task record init */
        script_handler_install(owner, 0, screen_fx1_callback0_stub);
        script_handler_install(owner, 0x0D, screen_fx1_callback13_stub); /* route 13 -> slot-47 hook */
        owner->sub_1D8->field_1A0 = 0;
        task->state_19 = 1;
        break;
    case 1:
        script_actor_step(owner);
        break;
    case 2: /* state 2 is entered externally */
        if (owner->byte_1FA == 1) {
            screen_effect_snapshot_params(owner, data); /* snapshot the clock into the record */
            node = task_create_payload_after_parent(task_layer6, screen_fx1_overlay_step, 0x30); /* overlay draw task */
            if (node == 0) {
                node = 0;
            } else {
                node->data_24 = data;
                node->owner_28 = task->owner_24;
                node->task_2C = task;
            }
            owner->node_264 = node;
            data->field_04 = 0;
            owner->byte_1FA = 0;
        }
        script_actor_step(owner);
        break;
    case 3:
        break;
    case 0xFE:
        break;
    case 0xFF: /* teardown */
        if (owner->data_25C != 0) {
            arena_free_list0(owner->data_25C);
            owner->data_25C = 0;
        }
        actor_script_state_free(owner);
        task->flags_18 |= 0x40;
        break;
    default:
        break;
    }
}
