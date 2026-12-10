typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80015640Inner {
    char pad_0[0xEC];
    u32 flags;
} Fn80015640Inner;

typedef struct Fn80015640Middle {
    char pad_0[0x4C];
    Fn80015640Inner *inner;
} Fn80015640Middle;

typedef struct Fn80015640Entry {
    char pad_0[0x24];
    Fn80015640Middle *middle;
} Fn80015640Entry;

typedef struct Fn80015640Task {
    char pad_0[0x18];
    u8 flags;
    u8 state;
} Fn80015640Task;

extern Fn80015640Entry *battle_character_tasks[];

void battle_character_start_queued_action(Fn80015640Entry *);

/* Task callback spawned by battle_camera_request_mode11. State 1 clears pending flags
   0x00100000/0x8 on the first 12 registry entries and advances each flagged
   entry with battle_character_start_queued_action, then falls into state 2, which finishes the task. */
void battle_camera_mode11_task(Fn80015640Task *task) {
    switch (task->state) {
    case 0:
        /* +0x19: task state; the first frame only advances */
        task->state = 1;
        break;
    case 1:
    {
        signed char i;

        for (i = 0; i < 12; i++) {
            Fn80015640Entry *entry = battle_character_tasks[i];

            if (entry != 0) {
                Fn80015640Middle *middle = entry->middle;
                u32 flags;
                Fn80015640Inner *inner;

                inner = middle->inner;
                flags = inner->flags;

                if ((flags & 0x00100000) != 0 || (flags & 0x00000008) != 0) {
                    inner->flags &= ~0x00100000;
                    inner->flags &= ~0x00000008;
                    battle_character_start_queued_action(entry);
                }
            }
        }

        task->state = 2;
    }
    case 2:
        /* 0x40 in task flags +0x18: task finished */
        task->flags |= 0x40;
        break;
    }
}
