typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80122D5CEntry {
    u8 first;
    u8 second;
    u16 duration;
} Fn80122D5CEntry;

typedef struct Fn80122D5CState {
    void *handle;
    u32 counter;
    u16 entry_index;
    u16 entry_count;
    u32 loop_count;
    u32 loop_limit;
    u8 value14;
    u8 value15;
    u8 active_first;
    u8 active_second;
    u8 value18;
    u8 pad19[3];
    Fn80122D5CEntry entries[31];
} Fn80122D5CState;

typedef struct Fn80122D5COwner {
    u8 pad0[0x19];
    u8 state;
} Fn80122D5COwner;

typedef struct Fn80122D5CInit {
    void *handle;
    void *entries;
    Fn80122D5CState *state;
    Fn80122D5COwner *owner;
} Fn80122D5CInit;

typedef struct Fn80122D5CObject {
    u8 pad0[0x18];
    u8 flags;
    u8 pad19[0xB];
    Fn80122D5CInit *init;
    Fn80122D5CState *state;
} Fn80122D5CObject;

extern const char ship_vibration_diagnostic[];
extern const char ship_vibration_source_name[];

void diagnostic_print_disabled(s32 color, ...);
void rumble_apply_packet(void *handle, void *value);

void ship_pad_vibration_task_step(Fn80122D5CObject *object)
{
    Fn80122D5CState *state = object->state;
    Fn80122D5CInit *init = object->init;
    u32 index;
    u32 current_index;
    u32 counter;
    u32 loop_limit;
    u32 duration;

    if (state == 0 || init == 0) {
        diagnostic_print_disabled((s32)0xffc0c0c0, ship_vibration_diagnostic, ship_vibration_source_name, 0x9f);
        state->entry_count = 0;
        object->flags |= 0x40;
        return;
    }

    if ((object->flags & 0x20) != 0 || init->owner->state != 2) {
        state->entry_count = 0;
        object->flags |= 0x40;
        return;
    }

    rumble_apply_packet(init->handle, &state->value14);
    counter = state->counter + 1;
    state->counter = counter;
    current_index = state->entry_index;
    duration = state->entries[current_index].duration;
    if (counter % duration != 0) {
        return;
    }

    index = current_index + 1;
    state->entry_index = (u16)index;
    if (state->entries[index & 0xffff].duration == 0) {
        loop_limit = state->loop_limit;
        if (loop_limit != 0 && ++state->loop_count >= loop_limit) {
            state->entry_count = 0;
            object->flags |= 0x40;
            return;
        }
        state->entry_index = 0;
    }

    state->counter = 0;
    state->active_first = state->entries[state->entry_index].first;
    state->active_second = state->entries[state->entry_index].second;
}
