typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Fn8007E44CWork {
    u16 counter;
    u16 limit;
    u8 payload[1];
} Fn8007E44CWork;

typedef struct Fn8007E44CInner {
    void *target;
    char pad_04[0x48];
    Fn8007E44CWork *work;
} Fn8007E44CInner;

typedef struct Fn8007E44CState {
    char pad_00[0x18];
    u8 flags;
    u8 mode;
    char pad_1A[0xA];
    Fn8007E44CInner *inner;
} Fn8007E44CState;

extern void chunk_edit_first_drawable_forward(void *target, void *payload, int arg2);

/* Object-kind task callback (entry 5 of battle_kind_task_callbacks and effect_character_kind_callbacks).
   Mode 0 counts up to work->limit, mode 1 calls chunk_edit_first_drawable_forward(target,
   payload, 0) every frame, and mode 3 (forced when target is null) sets
   task flag 0x40 to end the task. */
void battle_stage_node_colour_animation_task(Fn8007E44CState *state) {
    Fn8007E44CInner *inner = state->inner;
    Fn8007E44CWork *work = inner->work;
    void *target = inner->target;

    if (target == 0) {
        state->mode = 3;
    }

    switch (state->mode) {
    case 0:
        if (work->counter >= work->limit) {
            state->mode = 1;
        } else {
            work->counter++;
        }
        break;
    case 1:
        chunk_edit_first_drawable_forward(target, work->payload, 0);
        break;
    case 3:
        state->flags |= 0x40;
        break;
    }
}
