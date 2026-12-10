typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8003DEE0Payload {
    u32 flags_00;
    u8 pad_04[0x68];
    char name_6C[0x40];
} Fn8003DEE0Payload;

typedef struct Fn8003DEE0Task {
    u8 pad_00[0x24];
    Fn8003DEE0Payload *payload_24;
} Fn8003DEE0Task;

typedef struct Fn8003DEE0Slot {
    u8 pad_00[0x0C];
    void *handle_0C;
} Fn8003DEE0Slot;

typedef struct Fn8003DEE0Globals {
    u8 pad_00[0x6C];
    u32 flags_6C;
    u8 pad_70[0x50];
    Fn8003DEE0Slot slots_C0[2];
} Fn8003DEE0Globals;

extern Fn8003DEE0Globals battle_state;
extern void *task_layer4;
extern char battle_stv_bank_format[];

extern s16 battle_music_pick_category(void);
extern void sound_request_stop_by_id(void *handle);
extern Fn8003DEE0Task *task_set_task(void *allocator, void (*callback)(void *));
extern void arena_allocate_filled(void *destination, s32 size, s32 value);
extern void fn_8025CB24(char *buffer, const char *format, ...);
extern void battle_stv_load_task(void *task);

void battle_stv_start_next_load(void)
{
    s16 index;
    Fn8003DEE0Globals *globals;
    s8 i;
    Fn8003DEE0Task *task;

    index = battle_music_pick_category();
    globals = &battle_state;
    if ((globals->flags_6C & 0x1000) != 0) {
        globals->flags_6C &= ~0x1000;
        index++;
    } else {
        globals->flags_6C |= 0x1000;
    }

    for (i = 0; i < 2; i++) {
        if (battle_state.slots_C0[i].handle_0C != 0) {
            sound_request_stop_by_id(battle_state.slots_C0[i].handle_0C);
        }
    }

    task = task_set_task(task_layer4, battle_stv_load_task);
    arena_allocate_filled(&task->payload_24, 0xAC, 0);
    fn_8025CB24(task->payload_24->name_6C, battle_stv_bank_format, index);
    globals->flags_6C |= 0x80000000;
    task->payload_24->flags_00 |= 0x80000000;
}
