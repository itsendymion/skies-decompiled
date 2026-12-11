typedef unsigned int u32;

typedef struct BattleCameraRequestMode11Inner {
    char pad_0[0xEC];
    u32 flags;
} BattleCameraRequestMode11Inner;

typedef struct BattleCameraRequestMode11Middle {
    char pad_0[0x4C];
    BattleCameraRequestMode11Inner *inner;
} BattleCameraRequestMode11Middle;

typedef struct BattleCameraRequestMode11Entry {
    char pad_0[0x24];
    BattleCameraRequestMode11Middle *middle;
} BattleCameraRequestMode11Entry;

typedef struct BattleCameraRequestMode11Task {
    char pad_0[0x24];
    void *payload;
} BattleCameraRequestMode11Task;

extern BattleCameraRequestMode11Entry *battle_character_tasks[];
extern u32 battle_camera_globals[];
extern void *task_layer4;

int battle_pending_flag_task_allowed(void);
void battle_camera_mode11_task(void *);
BattleCameraRequestMode11Task *task_set_task(void *, void (*)(void *));
int arena_allocate_filled(void **, int, unsigned char);

void battle_camera_request_mode11(void) {
    signed char count = 0;

    if (battle_pending_flag_task_allowed() != 0) {
        signed char i;

        for (i = 0; i < 12; i++) {
            BattleCameraRequestMode11Entry *entry = battle_character_tasks[i];

            if (entry != 0) {
                u32 flags = entry->middle->inner->flags;

                if ((flags & 0x00100000) != 0 || (flags & 0x00000008) != 0) {
                    count++;
                }
            }
        }

        if (count != 0) {
            BattleCameraRequestMode11Task *task = task_set_task(task_layer4, battle_camera_mode11_task);

            arena_allocate_filled(&task->payload, 0x10, 0);
            battle_camera_globals[0x12] |= 0x10000000;
        }
    }
}
