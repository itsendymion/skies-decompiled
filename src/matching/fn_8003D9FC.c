typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } Fn8003D9FCSource;
typedef struct { char pad0[0x4C]; void *value4C; } Fn8003D9FCTargetInner;
typedef struct { char pad0[0x24]; Fn8003D9FCTargetInner *inner24; } Fn8003D9FCTarget;
typedef struct { char pad0[0x1C4]; int count1C4; } Fn8003D9FCGlobals;
typedef struct {
    char pad0[0x4];
    Fn8003D9FCTarget *target4;
    char pad8[0xA0];
    void *sourceA8;
} Fn8003D9FCPayload;
typedef struct { char pad0[0x24]; Fn8003D9FCPayload *payload24; } Fn8003D9FCNode;

extern void *task_layer4;
extern Fn8003D9FCGlobals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_point_light_task(void);
extern Fn8003D9FCNode *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_point_light_start(Fn8003D9FCSource *source, Fn8003D9FCTarget *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        Fn8003D9FCNode *node = task_set_task(task_layer4, battle_command_point_light_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0xAC, 0);
        {
            Fn8003D9FCPayload *payload = node->payload24;
            payload->sourceA8 = source_value;
            payload->target4 = target;
        }
    } else {
        return 0;
    }
    return 1;
}
