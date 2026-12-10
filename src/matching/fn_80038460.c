typedef unsigned int u32;

typedef struct Fn80038460Source {
    char pad_00[0x0C];
    void *field_0C;
} Fn80038460Source;

typedef struct Fn80038460Inner {
    char pad_00[0x4C];
    void *field_4C;
} Fn80038460Inner;

typedef struct Fn80038460Target {
    char pad_00[0x24];
    Fn80038460Inner *inner_24;
} Fn80038460Target;

typedef struct Fn80038460Globals {
    char pad_000[0x1C4];
    int count_1C4;
} Fn80038460Globals;

typedef struct Fn80038460Payload {
    char pad_00[0x08];
    Fn80038460Target *target_08;
    char pad_0C[0x2C];
    void *source_38;
} Fn80038460Payload;

typedef struct Fn80038460Node {
    char pad_00[0x24];
    Fn80038460Payload *payload_24;
} Fn80038460Node;

extern void *task_layer4;
extern Fn80038460Globals battle_state;
extern char battle_task_null_message[];
extern char battle_task_misaligned_message[];
extern int battle_command_params_apply_to_actor(void *arg0, void *arg1);
extern void battle_command_set_pose_task(void);
extern Fn80038460Node *task_set_task(void *arg0, void (*arg1)(void));
extern void debug_print_compiled_out(char *format, ...);
extern void arena_allocate_filled(void *arg0, int arg1, int arg2);

int battle_command_high_shd_start(Fn80038460Source *source, Fn80038460Target *target) {
    void *target_value = target->inner_24->field_4C;
    void *source_value = source->field_0C;

    if (battle_command_params_apply_to_actor(source_value, target_value) != 0) {
        Fn80038460Node *node = task_set_task(task_layer4, battle_command_set_pose_task);

        if (node == 0) {
            debug_print_compiled_out(battle_task_null_message);
        }
        if (((u32)node & 0x1F) != 0) {
            debug_print_compiled_out(battle_task_misaligned_message);
        }
        battle_state.count_1C4++;
        arena_allocate_filled(&node->payload_24, 0x3C, 0);
        {
            Fn80038460Payload *payload = node->payload_24;
            payload->source_38 = source_value;
            payload->target_08 = target;
        }
    } else {
        return 0;
    }
    return 1;
}
