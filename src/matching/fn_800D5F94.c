typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn800D5F94Entry {
    s16 frame;
    s16 resource;
    u32 word_04;
} Fn800D5F94Entry;

typedef struct Fn800D5F94Table {
    u16 mode;
    s16 count;
    Fn800D5F94Entry entries[1];
} Fn800D5F94Table;

typedef struct Fn800D5F94Resource {
    u8 pad_00[0x0C];
    s32 *value;
} Fn800D5F94Resource;

typedef struct Fn800D5F94Slot {
    u8 pad_00[8];
    Fn800D5F94Resource *resource;
} Fn800D5F94Slot;

typedef struct Fn800D5F94State {
    u8 pad_000[0x100];
    Fn800D5F94Slot **root;
    u8 pad_104[0xFC];
    s16 index;
    s16 frame;
    u8 pad_204[0x38];
    s32 value;
    u8 pad_240[0x20];
    Fn800D5F94Table *table;
} Fn800D5F94State;

u8 overlay_step_texture_table(Fn800D5F94State *state)
{
    Fn800D5F94Entry *entry;
    u8 result = 0;

    if (state->frame <= 1) {
        Fn800D5F94Entry *resourceEntry;

        entry = state->table->entries;
        state->index = state->index + 1;
        if (state->table->count <= state->index) {
            result = (u8)state->table->mode;
            switch (result) {
            case 1:
                state->index = state->table->count - 1;
                break;
            case 2:
                state->index = 0;
                break;
            case 3:
                state->index = state->table->count - 1;
                break;
            }
        }

        state->frame = entry[state->index].frame;
        resourceEntry = state->table->entries;
        resourceEntry += state->index;
        if (resourceEntry->resource >= 0) {
            s16 resource = resourceEntry->resource;
            u8 *root = (u8 *)*state->root;
            Fn800D5F94Resource *object =
                *(Fn800D5F94Resource **)(root + resource * 12 + 8);
            state->value = *object->value;
        } else {
            state->value = -1;
        }
    } else {
        state->frame = state->frame - 1;
    }

    return result;
}
