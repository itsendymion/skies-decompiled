typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleParticleSpawnTrailingCopyInner {
    s16 field_00;
    s16 field_02;
    s16 field_04;
    char pad_06[0x0E];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    char pad_20[0x0C];
    f32 field_2C;
    f32 field_30;
    char pad_34[0x0C];
    u32 flags_40;
    char pad_44[0x05];
    u8 byte_49;
    char pad_4A[0x1A6];
} BattleParticleSpawnTrailingCopyInner;

typedef struct BattleParticleSpawnTrailingCopyPayload {
    char pad_00[0x4C];
    BattleParticleSpawnTrailingCopyInner *inner_4C;
} BattleParticleSpawnTrailingCopyPayload;

typedef struct BattleParticleSpawnTrailingCopyNode {
    char pad_00[0x24];
    BattleParticleSpawnTrailingCopyPayload *payload_24;
} BattleParticleSpawnTrailingCopyNode;

extern const f32 lbl_80348638;
extern const f32 lbl_80348658;
extern void battle_falling_particle_task(void);
extern BattleParticleSpawnTrailingCopyNode *battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

void battle_particle_spawn_trailing_copy(BattleParticleSpawnTrailingCopyInner *record, s16 value) {
    BattleParticleSpawnTrailingCopyNode *node = battle_task_node_create_counted(battle_falling_particle_task);
    BattleParticleSpawnTrailingCopyInner *inner;

    arena_allocate_filled(&node->payload_24, 0x58, 0);
    arena_allocate_filled(&node->payload_24->inner_4C, 0x1F0, 0);
    inner = node->payload_24->inner_4C;
    *inner = *record;
    inner->field_00 = 0;
    {
        f32 value_30;
        f32 zero;

        zero = lbl_80348638;
        inner->field_02 = 0;
        value_30 = lbl_80348658;
        inner->flags_40 &= 0xF7FFFFFF;
        inner->field_04 = 0;
        inner->byte_49 = (u8)(0xFF / value);
        inner->field_14 = zero;
        inner->field_18 = zero;
        inner->field_1C = zero;
        inner->field_30 = value_30;
        inner->field_2C = zero;
    }
}
