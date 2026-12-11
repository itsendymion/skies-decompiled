typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct PositionalEmitterStartState PositionalEmitterStartState;
typedef struct PositionalEmitterStartTask PositionalEmitterStartTask;

struct PositionalEmitterStartState {
    void *owner_00;
    u32 value_04;
    u32 state_08;
    u8 flag_0C;
    u8 flag_0D;
    s8 kind_0E;
    u8 mode_0F;
    u16 value_10;
    u16 value_12;
    void *value_14;
    void *context_18;
    f32 first_1C;
    f32 second_20;
    f32 third_24;
    f32 fourth_28;
    void *context_2C;
    PositionalEmitterStartTask *previous_30;
    PositionalEmitterStartTask *next_34;
    u32 count_38;
    f32 random_3C;
    f32 current_40;
    f32 rate_44;
    f32 elapsed_48;
};

struct PositionalEmitterStartTask {
    void (*callback_00)(void);
    PositionalEmitterStartTask *next_04;
    PositionalEmitterStartTask *parent_08;
    void *context_0C;
    s32 size_10;
    s32 index_14;
    u8 flags_18;
    u8 state_19;
    u8 mode_1A;
    u8 child_count_1B;
    u32 value_1C;
    f32 value_20;
    PositionalEmitterStartState *state_24;
};

extern void *task_layer1;
extern PositionalEmitterStartTask *sound_emitter_list;
extern const f32 lbl_8034AB08;
extern const f64 lbl_8034AB10;

extern void positional_emitter_task(void);
extern PositionalEmitterStartTask *task_create_after_parent(void *parent, void (*callback)(void));
extern PositionalEmitterStartState *arena_allocate_tracked(u32 size);
extern s32 positional_sound_volume_pan(PositionalEmitterStartState *state);
extern void sound_handle_set_volume(void *object, s32 value);

void positional_emitter_start(void *owner, void *context, s8 kind, void *context2,
                 f32 first, f32 second, f32 third, f32 fourth)
{
    PositionalEmitterStartTask *task;

    task = task_create_after_parent(task_layer1, positional_emitter_task);
    task->state_24 = arena_allocate_tracked(0x4C);
    task->state_24->owner_00 = owner;
    task->state_24->state_08 = 0;
    task->state_24->flag_0C = 0;
    task->state_24->flag_0D = 0;
    task->state_24->context_18 = context;
    task->state_24->kind_0E = kind;
    task->state_24->value_10 = 0;
    task->state_24->first_1C = first;
    task->state_24->second_20 = second;
    task->state_24->third_24 = third;
    task->state_24->fourth_28 = fourth;
    task->state_24->random_3C = lbl_8034AB08;
    task->state_24->current_40 = lbl_8034AB08;
    task->state_24->rate_44 = lbl_8034AB08;
    task->state_24->context_2C = context2;
    task->state_24->previous_30 = 0;
    task->state_24->next_34 = sound_emitter_list;
    if (sound_emitter_list != 0) {
        sound_emitter_list->state_24->previous_30 = task;
    }
    sound_emitter_list = task;
    task->state_24->elapsed_48 = lbl_8034AB08;
    task->state_24->count_38 = 0;
    task->state_24->random_3C = (f32)positional_sound_volume_pan(task->state_24);
    task->state_24->current_40 = task->state_24->random_3C;
    task->state_24->rate_44 = lbl_8034AB08;
    sound_handle_set_volume(task->state_24->owner_00,
                (int)(task->state_24->current_40 - lbl_8034AB10));
}
