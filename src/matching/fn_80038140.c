typedef unsigned int u32;

typedef struct { char pad0[0xC]; void *valueC; } Fn80038140Source;
typedef struct { char pad0[0x4C]; void *value4C; } Fn80038140TargetInner;
typedef struct { char pad0[0x24]; Fn80038140TargetInner *inner24; } Fn80038140Target;
typedef struct { char pad0[0x1C4]; int count1C4; } Fn80038140Globals;
typedef struct {
    Fn80038140Target *target0;
    char pad4[0x4];
    void *source8;
} Fn80038140Payload;
typedef struct { char pad0[0x24]; Fn80038140Payload *payload24; } Fn80038140Node;

extern void *task_layer4;
extern Fn80038140Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *source, void *target);
extern void battle_command_all_fade_out_task(void);
extern Fn80038140Node *task_set_task(void *pool, void (*callback)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *out, int size, int value);

int battle_command_all_fade_out_start(Fn80038140Source *source, Fn80038140Target *target) {
    void *source_value = source->valueC;

    if (battle_command_params_apply_to_actor(source_value, target->inner24->value4C) != 0) {
        Fn80038140Node *node = task_set_task(task_layer4, battle_command_all_fade_out_task);
        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count1C4++;
        arena_allocate_filled(&node->payload24, 0xC, 0);
        {
            Fn80038140Payload *payload = node->payload24;
            payload->source8 = source_value;
            payload->target0 = target;
        }
    }
    return 1;
}
