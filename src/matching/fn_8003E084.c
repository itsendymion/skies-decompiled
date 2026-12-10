typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Fn8003E084Node {
    u8 pad_00[0x24];
    char *payload_24;
} Fn8003E084Node;

typedef struct Fn8003E084Globals {
    u8 pad_00[0x6C];
    u32 flags_6c;
} Fn8003E084Globals;

extern void *task_layer4;
extern char battle_stv_default_bank_name[];
extern Fn8003E084Globals battle_state;

extern void battle_stv_load_task(void);
extern Fn8003E084Node *task_set_task(void *owner, void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);
extern char *fn_8025F120(char *dst, const char *src);

void battle_stv_load_task_create_default(void) {
    Fn8003E084Node *node = task_set_task(task_layer4, battle_stv_load_task);

    arena_allocate_filled(&node->payload_24, 0xAC, 0);
    fn_8025F120(node->payload_24 + 0x6C, battle_stv_default_bank_name);
    battle_state.flags_6c |= 0x80000000;
}
