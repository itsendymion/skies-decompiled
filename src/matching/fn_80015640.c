typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCameraMode11TaskInner {
    char pad_0[0xEC];
    u32 flags;
} BattleCameraMode11TaskInner;

typedef struct BattleCameraMode11TaskMiddle {
    char pad_0[0x4C];
    BattleCameraMode11TaskInner *inner;
} BattleCameraMode11TaskMiddle;

typedef struct BattleCameraMode11TaskEntry {
    char pad_0[0x24];
    BattleCameraMode11TaskMiddle *middle;
} BattleCameraMode11TaskEntry;

typedef struct BattleCameraMode11TaskTask {
    char pad_0[0x18];
    u8 flags;
    u8 state;
} BattleCameraMode11TaskTask;

extern BattleCameraMode11TaskEntry *battle_character_tasks[];

void battle_character_start_queued_action(BattleCameraMode11TaskEntry *);

/* Task callback spawned by battle_camera_request_mode11. State 1 clears pending flags
   0x00100000/0x8 on the first 12 registry entries and advances each flagged
   entry with battle_character_start_queued_action, then falls into state 2, which finishes the task. */
void battle_camera_mode11_task(BattleCameraMode11TaskTask *task) {
    switch (task->state) {
    case 0:
        /* +0x19: task state; the first frame only advances */
        task->state = 1;
        break;
    case 1:
    {
        signed char i;

        for (i = 0; i < 12; i++) {
            BattleCameraMode11TaskEntry *entry = battle_character_tasks[i];

            if (entry != 0) {
                BattleCameraMode11TaskMiddle *middle = entry->middle;
                u32 flags;
                BattleCameraMode11TaskInner *inner;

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
