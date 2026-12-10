typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn800309E4Node Fn800309E4Node;

struct Fn800309E4Node {
    void (*callback)(void *);
    void *object;
    char pad_08[4];
    Fn800309E4Node *next;
};

typedef struct Fn800309E4Globals {
    char pad_00[0x6C];
    u32 flags_6C;
    char pad_70[0x58];
    Fn800309E4Node *head_C8;
} Fn800309E4Globals;

extern Fn800309E4Globals battle_state;
extern s32 current_battle_phase;

extern void battle_actors_collect_flags_all(void);
extern void battle_objects_dispatch_missing_capabilities(void);
extern void battle_camera_apply_body(void);
extern void task_run_scheduler_pass(void);
extern void arena_free_list0_clone(void *value);
extern void battle_deferred_queue_run(void);

void battle_frame_run_tasks(void) {
    Fn800309E4Node *node;

    if (battle_state.flags_6C & 0x800) {
        battle_state.flags_6C &= ~0x800U;
    }
    battle_state.flags_6C &= ~0x200U;

    switch (current_battle_phase) {
    case 3:
        battle_actors_collect_flags_all();
        break;
    case 2:
        battle_objects_dispatch_missing_capabilities();
        break;
    default:
        break;
    }

    battle_camera_apply_body();
    task_run_scheduler_pass();

    node = battle_state.head_C8;
    while (node != 0) {
        node->callback(node->object);
        node = node->next;
    }

    node = battle_state.head_C8;
    while (node != 0) {
        Fn800309E4Node *current = node;
        node = node->next;
        arena_free_list0_clone(current);
    }
    battle_state.head_C8 = 0;
    battle_deferred_queue_run();
}
