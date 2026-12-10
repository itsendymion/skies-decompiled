typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800581B8Config {
    u8 pad_00[0x14];
    s16 action_14;
    s16 modulus_16;
    s16 base_18;
    s16 x_1A;
    s16 y_1C;
    u8 pad_1E[2];
    u8 extra_20[4];
} Fn800581B8Config;

typedef struct Fn800581B8Data {
    s16 timer_00;
    u8 pad_02[2];
    void *object_04;
    u8 pad_08[8];
    Fn800581B8Config *config_10;
    s16 ids_14[8];
    s16 slots_24[8];
    s8 count_34;
} Fn800581B8Data;

typedef struct Fn800581B8Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn800581B8Data *data_24;
} Fn800581B8Task;

typedef struct Fn800581B8Inner {
    u8 pad_00[6];
    s16 kind_06;
    u8 pad_08[0xE4];
    u32 flags_EC;
} Fn800581B8Inner;

typedef struct Fn800581B8Outer {
    u8 pad_00[0x4C];
    Fn800581B8Inner *inner_4C;
} Fn800581B8Outer;

typedef struct Fn800581B8Object {
    u8 pad_00[0x24];
    Fn800581B8Outer *outer_24;
} Fn800581B8Object;

extern u8 battle_state[];

extern u8 battle_grid_collect_rectangle(void *object, s16 *values, s8 x, s8 y, u8 *extra, s8 enabled);
extern s32 game_rand(void);
extern Fn800581B8Object *battle_character_find_by_id_or_first(s8 index);
extern s32 battle_character_start_action_motion(Fn800581B8Object *object, s16 action, s16 slot);
extern void battle_command_task_abort_check(Fn800581B8Config *config, u8 *state);

void battle_command_pause_range_task(Fn800581B8Task *task) {
    Fn800581B8Data *d = task->data_24;
    Fn800581B8Config *config;
    Fn800581B8Object *object;
    Fn800581B8Inner *inner;
    s8 alive = 0;
    s8 i;
    s32 random;

    switch (task->state_19) {
    case 0:
        config = d->config_10;
        d->count_34 = battle_grid_collect_rectangle(d->object_04, d->ids_14, config->x_1A, config->y_1C, config->extra_20, 0);
        if (d->count_34 == 0) {
            task->state_19 = 0xFA;
            break;
        }
        task->state_19 = 1;
    case 1:
        for (i = 0; i < d->count_34; i++) {
            config = d->config_10;
            random = game_rand();
            random %= config->modulus_16;
            d->slots_24[i] = config->base_18 + random;
        }
        task->state_19 = 2;
    case 2:
        if (d->timer_00 >= d->config_10->base_18) {
            for (i = 0; i < d->count_34; i++) {
                if (d->slots_24[i] == d->timer_00 && d->ids_14[i] >= 0) {
                    object = battle_character_find_by_id_or_first(d->ids_14[i]);
                    if (object != 0) {
                        inner = object->outer_24->inner_4C;
                        if (inner->kind_06 != 0xE) {
                            inner->flags_EC |= 1;
                            if (battle_character_start_action_motion(object, d->config_10->action_14, -1) == 0) {
                                inner->flags_EC &= ~1U;
                            }
                        }
                    }
                    d->ids_14[i] = -1;
                }
                if (d->ids_14[i] >= 0) {
                    alive++;
                }
            }
            if (alive == 0) {
                task->state_19 = 0xFA;
            }
        }
        break;
    case 0xF9:
    case 0xFA:
        task->flags_18 |= 0x40;
        (*(s32 *)(battle_state + 0x1C4))--;
        return;
    }
    d->timer_00++;
    battle_command_task_abort_check(d->config_10, &task->state_19);
}
