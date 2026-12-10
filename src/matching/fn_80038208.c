typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } Fn80038208Source;
typedef struct { char pad0[0x4C]; void *value4C; } Fn80038208TargetInner;
typedef struct { char pad0[0x24]; Fn80038208TargetInner *inner24; } Fn80038208Target;
typedef struct { char pad0[0x1C4]; int count1C4; } Fn80038208Globals;
typedef struct {
    char pad0[0x78];
    Fn80038208Target *target78;
    char pad7C[0x38];
    void *sourceB4;
} Fn80038208Payload;
typedef struct { char pad0[0x24]; Fn80038208Payload *payload24; } Fn80038208Node;

extern void *task_layer4;
extern Fn80038208Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_sys_camera2_task(void);
extern Fn80038208Node *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_sys_camera2_start(Fn80038208Source *source, Fn80038208Target *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        Fn80038208Node *node = task_set_task(task_layer4, battle_command_sys_camera2_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0xB8, 0);
        {
            Fn80038208Payload *payload = node->payload24;
            payload->sourceB4 = source_value;
            payload->target78 = target;
        }
    }
    return 1;
}
