typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } Fn8003A830Source;
typedef struct { char pad0[0x4C]; void *value4C; } Fn8003A830TargetInner;
typedef struct { char pad0[0x24]; Fn8003A830TargetInner *inner24; } Fn8003A830Target;
typedef struct { char pad0[0x1C4]; int count1C4; } Fn8003A830Globals;
typedef struct {
    char pad0[0x4];
    Fn8003A830Target *target4;
    char pad8[0x1C];
    void *source24;
} Fn8003A830Payload;
typedef struct { char pad0[0x24]; Fn8003A830Payload *payload24; } Fn8003A830Node;

extern void *task_layer4;
extern Fn8003A830Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_hold_at_attachment_task(void);
extern Fn8003A830Node *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_model_bind_start(Fn8003A830Source *source, Fn8003A830Target *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        Fn8003A830Node *node = task_set_task(task_layer4, battle_command_hold_at_attachment_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0x2C, 0);
        {
            Fn8003A830Payload *payload = node->payload24;
            payload->source24 = source_value;
            payload->target4 = target;
        }
    } else {
        return 0;
    }
    return 1;
}
