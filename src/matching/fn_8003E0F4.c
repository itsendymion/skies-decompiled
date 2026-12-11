typedef signed char s8;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct BattleStvLoadTaskCreateIndexedPayload {
    u32 flags_00;
    u8 pad_04[0x68];
    char name_6c[0x10];
    char secondary_name_7c[0x30];
} BattleStvLoadTaskCreateIndexedPayload;

typedef struct BattleStvLoadTaskCreateIndexedNode {
    u8 pad_00[0x24];
    BattleStvLoadTaskCreateIndexedPayload *payload_24;
} BattleStvLoadTaskCreateIndexedNode;

typedef struct BattleStvLoadTaskCreateIndexedGlobals {
    u8 pad_00[0x6C];
    u32 flags_6c;
} BattleStvLoadTaskCreateIndexedGlobals;

extern void *task_layer4;
extern char battle_stv_indexed_bank_format[];
extern BattleStvLoadTaskCreateIndexedGlobals battle_state;

extern void battle_stv_load_task(void);
extern BattleStvLoadTaskCreateIndexedNode *task_set_task(void *owner, void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);
extern void fn_8025CB24(char *dst, const char *format, ...);

void battle_stv_load_task_create_indexed(s8 first, s8 second) {
    BattleStvLoadTaskCreateIndexedNode *node = task_set_task(task_layer4, battle_stv_load_task);

    arena_allocate_filled(&node->payload_24, 0xAC, 0);
    fn_8025CB24(node->payload_24->name_6c, battle_stv_indexed_bank_format, first);
    battle_state.flags_6c |= 0x80000000;

    if (second >= 0) {
        node->payload_24->flags_00 |= 0x40000000U;
        fn_8025CB24(node->payload_24->secondary_name_7c, battle_stv_indexed_bank_format,
                    second);
    }
}
