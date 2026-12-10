typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef struct Vec3 {
    f32 x, y, z;
} Vec3;
typedef struct Entry {
    Vec3 *positions;
    u32 *colors;
    u32 *values;
    u32 count;
    void *resource;
    u32 flags;
    Vec3 scale, rotation, angles;
} Entry;
typedef struct Callback {
    u32 words[4];
} Callback;
typedef struct State {
    s16 current, start, end;
    u8 reserved06[2];
    Vec3 first, second, third;
    f32 step, scale;
    u32 reserved34;
    void *resource;
    u32 reserved3c;
    u32 flags;
    u8 alpha, alpha_step;
    s16 bounce, bounce_limit;
    u8 reserved4a[2];
    u32 count;
    Entry *entries;
    Entry entry;
    Vec3 positions[3];
    u32 colors[3];
    u32 values[3];
    u32 reservedcc;
    u32 handle;
    s32 enabled;
    Callback callback;
} State;
typedef struct Payload {
    u8 reserved00[0x4c];
    State *state;
    void *resource;
    s32 other;
} Payload;
typedef struct Task {
    u8 reserved00[0x24];
    Payload *payload;
} Task;
typedef struct Settings {
    u8 reserved00[0x10];
    f32 step;
    s16 divisor, end;
    f32 alpha;
    u8 reserved1c[8];
    Entry *entries;
} Settings;
typedef struct Owner {
    u8 reserved00[8];
    void *resource;
    u8 reserved0c[4];
    u8 *record;
    u8 reserved14[0x38];
    Settings *settings;
} Owner;
typedef struct Parent {
    u8 reserved00[0x24];
    Owner *owner;
} Parent;
extern void battle_falling_model_piece_task(Task *task);
extern Task *battle_task_node_create_counted(void (*callback)(Task *));
extern int arena_allocate_filled(void *out, s32 size, u8 fill);
extern void battle_vector_copy(const Vec3 *source, Vec3 *dest);
extern void battle_parse_save_command_name(void *source, u32 *result);
extern const f32 lbl_803486B8, lbl_8034869C, lbl_803486A4;
void battle_fragment_spawn_falling_piece(Parent *parent, s16 index, s32 enabled, const Callback *callback) {
    Entry *entry;
    Vec3 *first, *second;
    State *state;
    Task *task;
    Settings *settings;
    Entry *entries;
    Owner *owner;
    u32 position_offset, word_offset;
    s8 i;
    u32 handle;
    s32 divisor;
    owner = parent->owner;
    settings = owner->settings;
    entries = settings->entries;
    if (entries[index].values == 0)
        return;
    task = battle_task_node_create_counted(battle_falling_model_piece_task);
    arena_allocate_filled(&task->payload, sizeof(Payload), 0);
    arena_allocate_filled(&task->payload->state, sizeof(State), 0);
    state = task->payload->state;
    entry = &entries[index];
    first = &entry->scale;
    state->resource = owner->resource;
    battle_vector_copy(first, &state->first);
    second = &entry->rotation;
    battle_vector_copy(second, &state->second);
    state->step = settings->step;
    state->scale = lbl_803486B8;
    state->flags = 0xB4000000;
    state->bounce_limit = 5;
    state->start = 0;
    state->end = settings->end;
    state->alpha = (s32)(lbl_803486A4 * (lbl_8034869C + settings->alpha));
    state->callback = *callback;
    divisor = settings->divisor;
    if ((s16)divisor != 0)
        state->alpha_step = state->alpha / divisor;
    else
        state->alpha_step = state->alpha;
    state->count = 1;
    state->entries = &state->entry;
    state->entries->resource = entries[index].resource;
    state->entries->flags = entries[index].flags;
    battle_vector_copy(first, &state->entries->scale);
    battle_vector_copy(second, &state->entries->rotation);
    state->entries->positions = state->positions;
    state->entries->colors = state->colors;
    state->entries->values = state->values;
    word_offset = position_offset = 0;
    for (i = 0; i < 3; i++, position_offset += sizeof(Vec3), word_offset += sizeof(u32)) {
        *(Vec3 *)((u8 *)state->entries->positions + position_offset) =
            *(Vec3 *)((u8 *)entry->positions + position_offset);
        *(u32 *)((u8 *)state->entries->colors + word_offset) =
            *(u32 *)((u8 *)entry->colors + word_offset);
        *(u32 *)((u8 *)state->entries->values + word_offset) =
            *(u32 *)((u8 *)entry->values + word_offset);
    }
    state->entries->count = entries[index].count;
    entries[index].count = 0;
    battle_parse_save_command_name(owner->record + 12, &handle);
    state->handle = handle;
    state->enabled = enabled;
}
