typedef unsigned char u8;

typedef struct BattleCameraCreateTargetTaskPayload {
    u8 pad_00[0x6C];
    void *field_6C;
} BattleCameraCreateTargetTaskPayload;

typedef struct BattleCameraCreateTargetTaskNode {
    u8 pad_00[0x24];
    BattleCameraCreateTargetTaskPayload *payload_24;
} BattleCameraCreateTargetTaskNode;

extern void *battle_debug_root;
extern void *task_layer4;
extern void battle_camera_target_task(void);
extern BattleCameraCreateTargetTaskNode *task_set_task(void *pool, void (*callback)(void));
extern void *arena_allocate_tracked(int size);
extern void *memset(void *dst, int value, unsigned int size);
extern void arena_allocate_filled(void *out, int size, int value);
extern void battle_camera_install_body(int index, void *payload);

void battle_camera_create_target_task(void)
{
    if (battle_debug_root == 0) {
        BattleCameraCreateTargetTaskNode *node = task_set_task(task_layer4, battle_camera_target_task);

        if (node != 0) {
            node->payload_24 = arena_allocate_tracked(0x70);
            memset(node->payload_24, 0, 0x70);
            arena_allocate_filled(&node->payload_24->field_6C, 0x38, 0);
            battle_camera_install_body(0, node->payload_24);
        }
    }
}
