typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleStageLoadModelInput {
    s32 key_00;
    void *data_04;
    u32 size_08;
} BattleStageLoadModelInput;

typedef struct BattleStageLoadModelNode BattleStageLoadModelNode;

typedef struct BattleStageLoadModelGlobal {
    u16 sequence_00;
    unsigned char state_02[0x22];
    void *payload_end_24;
} BattleStageLoadModelGlobal;

struct BattleStageLoadModelNode {
    u32 identifier_00;
    s16 state_04;
    u16 field_06;
    void *payload_08;
    char name_0C[0x28];
    BattleStageLoadModelNode *previous_34;
    BattleStageLoadModelNode *next_38;
};

extern const char battle_stage_model_format[];
extern BattleStageLoadModelGlobal battle_stage_state;
extern BattleStageLoadModelNode *battle_loaded_resources;

extern void *arena_allocate_tracked(u32 size);
extern void *model_load_register_textures(void *payload);
extern void battle_model_skip_chunk_headers(BattleStageLoadModelNode *node);
extern int fn_8025EF88(const char *left, const char *right);
extern int fn_8025CB24(char *destination, const char *format, ...);
extern char *fn_8025F120(char *destination, const char *source);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void *memset(void *destination, int value, u32 size);

void battle_stage_load_model(BattleStageLoadModelInput *input) {
    char name[0x20];
    BattleStageLoadModelNode *next;
    BattleStageLoadModelNode *node;

    fn_8025CB24(name, battle_stage_model_format, battle_stage_state.sequence_00, (s16)input->key_00);
    node = battle_loaded_resources;

    if (node->payload_08 == 0) {
        void *payload;

        payload = arena_allocate_tracked(input->size_08);
        memcpy(payload, input->data_04, input->size_08);
        node->payload_08 = model_load_register_textures(payload);
        battle_model_skip_chunk_headers(node);
        fn_8025F120(node->name_0C, name);
        node->state_04 = 0;
    } else {
        for (;;) {
            if (node->payload_08 != 0) {
                if (fn_8025EF88(name, node->name_0C) == 0) {
                    break;
                }
            }

            if (node->next_38 != 0) {
                node = node->next_38;
            } else {
                void *payload;

                node->next_38 = arena_allocate_tracked(0x44);
                next = node->next_38;
                memset(next, 0, 0x44);
                next->previous_34 = node;
                payload = arena_allocate_tracked(input->size_08);
                memcpy(payload, input->data_04, input->size_08);
                next->payload_08 = model_load_register_textures(payload);
                battle_model_skip_chunk_headers(next);
                fn_8025F120(next->name_0C, name);
                next->state_04 = 0;
                break;
            }
        }
    }
}
