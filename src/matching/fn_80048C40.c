typedef float f32;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleShatterSpawnTaskInput {
    u8 prefix[0x1C];
    f32 translation_x;
    f32 translation_y;
    f32 translation_z;
    u32 value_28;
    s32 angle;
    u32 value_30;
    u32 suffix[6];
} BattleShatterSpawnTaskInput;

typedef struct BattleShatterSpawnTaskVector {
    f32 x;
    f32 y;
    f32 z;
} BattleShatterSpawnTaskVector;

typedef struct BattleShatterSpawnTaskPair {
    u32 first;
    u32 second;
} BattleShatterSpawnTaskPair;

typedef struct BattleShatterSpawnTaskSource {
    BattleShatterSpawnTaskPair pair_00;
    BattleShatterSpawnTaskPair pair_08;
} BattleShatterSpawnTaskSource;

typedef struct BattleShatterSpawnTaskChild {
    s16 value_00;
    s16 value_02;
    u8 vector_bytes[0x0C];
    f32 value_10;
    s16 value_14;
    s16 value_16;
    f32 value_18;
    u32 padding_1C[3];
    void *matrix;
    u32 value_2C;
    u32 value_30;
    BattleShatterSpawnTaskPair pair_34;
    BattleShatterSpawnTaskPair pair_3C;
} BattleShatterSpawnTaskChild;

typedef struct BattleShatterSpawnTaskPayload {
    BattleShatterSpawnTaskInput record;
    BattleShatterSpawnTaskChild *child;
} BattleShatterSpawnTaskPayload;

typedef struct BattleShatterSpawnTaskNode {
    u8 padding[0x24];
    BattleShatterSpawnTaskPayload *payload;
} BattleShatterSpawnTaskNode;

extern void battle_shatter_task(void);
extern BattleShatterSpawnTaskNode *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *address, s32 size, s32 value);
extern void battle_vector_copy(void *source, void *destination);
extern void *arena_allocate_tracked(s32 size);
extern void *memcpy(void *destination, const void *source, unsigned long size);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_translate_by_vector(void *matrix, BattleShatterSpawnTaskVector *translation);
extern void render_matrix_rotate_y(void *matrix, s32 angle);
extern f32 lbl_803486A0;

void battle_shatter_spawn_task(BattleShatterSpawnTaskInput *input, void *optional_matrix,
                 f32 value_10, s32 value_02, void *vector_source,
                 s16 value_14, s16 value_16, s32 value_30,
                 BattleShatterSpawnTaskSource *source, f32 value_18)
{
    BattleShatterSpawnTaskNode *node;
    BattleShatterSpawnTaskPayload *payload;
    BattleShatterSpawnTaskChild *child;
    BattleShatterSpawnTaskVector translation;
    void *matrix;
    f32 zero;

    node = battle_task_node_create_counted(battle_shatter_task);
    arena_allocate_filled(&node->payload, 0x58, 0);
    payload = node->payload;
    payload->record = *input;
    arena_allocate_filled(&payload->child, 0x44, 0);
    child = payload->child;
    child->value_02 = (s16)value_02;
    battle_vector_copy(vector_source, &child->vector_bytes[0]);
    child->value_10 = value_10;
    child->value_14 = value_14;
    child->value_18 = value_18;
    child->value_16 = value_16;
    child->value_2C = source->pair_08.first;
    child->pair_34 = source->pair_00;
    child->pair_3C = source->pair_08;

    if (optional_matrix != 0) {
        child->matrix = arena_allocate_tracked(0x40);
        memcpy(child->matrix, optional_matrix, 0x40);
    } else {
        child->matrix = arena_allocate_tracked(0x40);
        matrix = child->matrix;
        translation.x = input->translation_x;
        translation.y = input->translation_y;
        translation.z = input->translation_z;
        render_matrix_set_identity(matrix);
        render_matrix_translate_by_vector(matrix, &translation);
        render_matrix_rotate_y(matrix, input->angle);
        zero = lbl_803486A0;
        payload->record.translation_x = zero;
        payload->record.translation_y = zero;
        payload->record.translation_z = zero;
        payload->record.value_28 = 0;
        payload->record.angle = 0;
        payload->record.value_30 = 0;
    }
    child->value_30 = (u32)value_30;
}
