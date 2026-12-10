typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef struct Table {
    void *entries;
    u32 count;
} Table;
typedef struct OwnerState {
    char pad0[0x70];
    s32 finished;
    char pad74[0x7C];
    u32 flags;
} OwnerState;
typedef struct OwnerPayload {
    char pad0[8];
    Table *table;
    char padC[0x3C];
    Table *fallback;
    OwnerState *state;
} OwnerPayload;
typedef struct Owner {
    char pad0[0x24];
    OwnerPayload *payload;
} Owner;
typedef struct Config {
    char pad0[0x18];
    s16 table[0x80];
    s16 first, last;
} Config;
typedef struct State {
    u16 tick;
    u16 field2;
    Owner *owner;
    Config config;
} State;
typedef struct Payload {
    char pad0[8];
    Table *table;
    char padC[0x40];
    State *state;
} Payload;
typedef struct Task {
    char pad0[0x18];
    u8 flags, state;
    char pad1A[0xA];
    Payload *payload;
} Task;
typedef struct Globals {
    char pad0[0x1C4];
    s32 queued;
} Globals;
extern Globals battle_state;
extern s16 battle_effect_keyframe_value(s16 tick, s16 *table, s16 first, s16 last);
extern s16 battle_texture_find_tk_or_tx(Table *table);
extern void battle_texture_list_copy_entry(Table *destination, u16 destination_index, Table *source,
                        u16 source_index);
extern void arena_free_list0_clone(void *state);
extern int battle_command_task_abort_check(void *config, u8 *state);
void battle_texture_animation_effect_task(Task *task) {
    Payload *payload = task->payload;
    State *state = payload->state;
    OwnerState *owner_state = state->owner->payload->state;
    switch (task->state) {
    case 1:
        owner_state->flags &= ~8u;
        task->state = 2;
        break;
    case 0:
        if (owner_state->flags & 8) {
            task->state = 1;
            return;
        }
        task->state = 2;
    case 2:
        if (owner_state->flags & 8) {
            task->state = 250;
            return;
        }
        {
            s16 selected = battle_effect_keyframe_value((s16)state->tick, state->config.table,
                                       state->config.first, state->config.last);
            if (selected >= 0) {
                s16 destination = battle_texture_find_tk_or_tx(state->owner->payload->table);
                if (payload->table != 0)
                    battle_texture_list_copy_entry(state->owner->payload->table, (u16)destination, payload->table,
                                (u16)selected);
                else if (state->owner->payload->fallback != 0)
                    battle_texture_list_copy_entry(state->owner->payload->table, (u16)destination,
                                state->owner->payload->fallback, (u16)selected);
                else
                    task->state = 250;
            }
        }
        if (owner_state->finished != 0)
            task->state = 250;
        break;
    case 249:
    case 250:
        arena_free_list0_clone(state);
        task->flags |= 0x40;
        battle_state.queued--;
        return;
    default:
        break;
    }
    state->tick++;
    battle_command_task_abort_check(&state->config, &task->state);
}
