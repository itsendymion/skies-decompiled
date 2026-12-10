typedef unsigned int u32;

typedef struct Fn80015580Inner {
    char pad_0[0xEC];
    u32 flags;
} Fn80015580Inner;

typedef struct Fn80015580Middle {
    char pad_0[0x4C];
    Fn80015580Inner *inner;
} Fn80015580Middle;

typedef struct Fn80015580Entry {
    char pad_0[0x24];
    Fn80015580Middle *middle;
} Fn80015580Entry;

typedef struct Fn80015580Task {
    char pad_0[0x24];
    void *payload;
} Fn80015580Task;

extern Fn80015580Entry *battle_character_tasks[];
extern u32 battle_camera_globals[];
extern void *task_layer4;

int battle_pending_flag_task_allowed(void);
void battle_camera_mode11_task(void *);
Fn80015580Task *task_set_task(void *, void (*)(void *));
int arena_allocate_filled(void **, int, unsigned char);

void battle_camera_request_mode11(void) {
    signed char count = 0;

    if (battle_pending_flag_task_allowed() != 0) {
        signed char i;

        for (i = 0; i < 12; i++) {
            Fn80015580Entry *entry = battle_character_tasks[i];

            if (entry != 0) {
                u32 flags = entry->middle->inner->flags;

                if ((flags & 0x00100000) != 0 || (flags & 0x00000008) != 0) {
                    count++;
                }
            }
        }

        if (count != 0) {
            Fn80015580Task *task = task_set_task(task_layer4, battle_camera_mode11_task);

            arena_allocate_filled(&task->payload, 0x10, 0);
            battle_camera_globals[0x12] |= 0x10000000;
        }
    }
}
