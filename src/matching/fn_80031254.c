typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct BattleWorkTaskCreateDerivedPayload {
    void *source_00;
    void *resolved_04;
    u16 state_08;
    s16 value_0A;
    s16 value_0C;
    u16 state_0E;
} BattleWorkTaskCreateDerivedPayload;

typedef struct BattleWorkTaskCreateDerivedTask {
    void *callback_00;
    struct BattleWorkTaskCreateDerivedTask *next_04;
    struct BattleWorkTaskCreateDerivedTask *parent_08;
    void *field_0C;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 state_1A;
    u8 child_count_1B;
    s32 state_1C;
    float value_20;
    BattleWorkTaskCreateDerivedPayload *payload_24;
} BattleWorkTaskCreateDerivedTask;

extern void *task_layer4;

extern void battle_pair_task_launch_left(void);
extern void battle_actor_effective_mode(void *source, s16 *value_a, s16 *value_c);
extern void *battle_character_resolve_partner(void *source);
extern BattleWorkTaskCreateDerivedTask *task_set_task(void *owner, void (*callback)(void));
extern void arena_allocate_filled(void *out, int size, int value);

void battle_work_task_create_derived(void *source)
{
    s16 value_a;
    s16 value_c;
    void *resolved;
    BattleWorkTaskCreateDerivedTask *task;

    battle_actor_effective_mode(source, &value_a, &value_c);
    resolved = battle_character_resolve_partner(source);
    task = task_set_task(task_layer4, battle_pair_task_launch_left);
    arena_allocate_filled(&task->payload_24, 0x10, 0);
    task->payload_24->source_00 = source;
    task->payload_24->resolved_04 = resolved;
    task->payload_24->value_0A = value_a;
    task->payload_24->value_0C = value_c;
}
