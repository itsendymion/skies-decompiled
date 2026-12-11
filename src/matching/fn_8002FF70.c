typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleDeferredQueueRunNode BattleDeferredQueueRunNode;
typedef void (*Fn8002FF70Callback)(void *argument);

struct BattleDeferredQueueRunNode {
    Fn8002FF70Callback callback;
    void *argument;
    BattleDeferredQueueRunNode *previous;
    BattleDeferredQueueRunNode *next;
    u32 flags;
};

typedef struct BattleDeferredQueueRunGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
    u8 pad_70[0x54];
    BattleDeferredQueueRunNode *head_C4;
} BattleDeferredQueueRunGlobals;

extern BattleDeferredQueueRunGlobals battle_state;
extern int battle_two_pass_state[];
extern int current_battle_phase;

extern void capture_copy_frame(void);
extern void deferred_replay_sorted(int value);
extern void video_end_frame(void);
extern void boot_set_depth_state_and_quad(void);
extern void arena_free_list0_clone(void *allocation);
extern void battle_rumble_packet_flush(void);

void battle_deferred_queue_run(void) {
    BattleDeferredQueueRunNode *node;
    BattleDeferredQueueRunNode *second;
    BattleDeferredQueueRunNode *third;
    BattleDeferredQueueRunNode *first;

    node = battle_state.head_C4;
    while (node != 0) {
        if (node->flags & 0x80000000u) {
            node->callback(node->argument);
        }
        node = node->next;
    }

    if (battle_state.flags_6C & 0x40000000u) {
        capture_copy_frame();
    }

    if (battle_two_pass_state[0] != 0) {
        first = battle_state.head_C4;
        if (first != 0) {
            second = first->next;
            third = second->next;
            if (second != 0 && third != 0) {
                battle_state.head_C4 = first;
                first->next = third;
                third->next = second;
                second->next = 0;
            }
        }
    }

    node = battle_state.head_C4;
    if (node != 0) {
        deferred_replay_sorted(1);
        video_end_frame();
        boot_set_depth_state_and_quad();
        while (node != 0) {
            if ((node->flags & 0x80000000u) == 0) {
                node->callback(node->argument);
            }
            node = node->next;
        }
    }

    node = battle_state.head_C4;
    while (node != 0) {
        BattleDeferredQueueRunNode *current = node;
        node = node->next;
        arena_free_list0_clone(current);
    }
    battle_state.head_C4 = 0;

    if (current_battle_phase != 5) {
        battle_state.flags_6C &= ~0x20000000u;
    }
    battle_rumble_packet_flush();
}
