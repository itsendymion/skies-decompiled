typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Entry16 {
    u32 field_00;
    void *resource;
    u32 fields_08[2];
} Entry16;
typedef struct Entry24 {
    u32 field_00;
    void *resource;
    u32 fields_08[4];
} Entry24;
typedef struct State {
    u8 fields_00[0x94];
    u32 selection[15];
    void *entries;
    u8 fields_D4[6];
    u16 format;
} State;
typedef struct Payload {
    u8 fields_00[0x14];
    s16 count;
    u8 fields_16[0x36];
    State *state;
} Payload;
typedef struct Actor {
    u8 fields_00[0x24];
    Payload *payload;
} Actor;
extern s16 bit_array_set_clear_test(s16 index, u32 *selection, int mode);
extern void arena_free_list0_clone(void *allocation);
void battle_state_free_rotation_track(Actor *actor) {
    Payload *payload;
    int count;
    int format;
    s16 index;
    State *state;
    Entry16 *short_entry;
    Entry24 *long_entry;
    s16 scan;
    int selected = 0;

    payload = actor->payload;
    state = payload->state;
    for (scan = 0; scan < 15; scan++) {
        if (state->selection[scan] != 0) {
            selected = 1;
            break;
        }
    }
    if (selected != 0) {
        count = payload->count > 480 ? 480 : payload->count;
        format = state->format & 15;
        switch (format) {
        case 2:
            short_entry = state->entries;
            break;
        case 3:
            long_entry = state->entries;
            break;
        default:
            return;
        }
        for (index = 0; index < (s16)count; index++) {
            if (bit_array_set_clear_test(index, state->selection, 2) != 0) {
                switch (format) {
                case 2:
                    arena_free_list0_clone(short_entry->resource);
                    break;
                case 3:
                    arena_free_list0_clone(long_entry->resource);
                    break;
                }
            }
            switch (format) {
            case 2:
                short_entry++;
                break;
            case 3:
                long_entry++;
                break;
            }
        }
        arena_free_list0_clone(state->entries);
        for (index = 0; index < 15; index++)
            state->selection[index] = 0;
    }
}
