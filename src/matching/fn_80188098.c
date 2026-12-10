typedef unsigned char u8;
typedef signed char s8;

typedef struct Item {
    short x;
    short y;
    float scale;
    float depth;
    s8 kind;
} Item;

typedef struct State {
    float first;
    float scale;
    void *arg8;
    void *argC;
    float a;
    float b;
    float offset;
    float amount;
} State;

typedef struct Resource {
    char pad[0x14];
    float x;
    float y;
} Resource;

typedef struct Selection {
    u8 pad_00[0x14];
    int selected_14;
} Selection;

typedef struct Menu {
    Selection *selection_00;
    s8 enabled_04;
} Menu;

typedef struct Object {
    u8 pad_00[0x2C];
    float x_2C;
    float y_30;
    u8 pad_34[0x40];
    State state_74;
    u8 pad_94[0x28];
    Menu *menu_BC;
} Object;

extern void *field_menu_sprites2;
extern Resource *sprite_file_find_group(void *table, int id);
extern void sprite_group_draw_quads_state2_default(Resource *resource, float depth, float scale, float scale_x, float scale_y,
                        void *argC, void *arg8, int mode);
extern void command_row_draw_slot_marker(Item *item, State *state);

static inline int slot_enabled(int mask, int slot)
{
    return (mask & (1 << slot)) != 0;
}

void command_row_slot_markers(Object *object)
{
    Item item;
    short x = (int)object->x_2C;
    short y = object->y_30;
    short slot;
    State *state = &object->state_74;
    Menu *menu = object->menu_BC;
    int slot_x = x;
    Resource *resource;

    for (slot = 0; slot < 6; slot++) {
        if (slot_enabled(menu->enabled_04, slot) == 1) {
            float scale;

            if (slot == menu->selection_00->selected_14) {
                scale = 1.0f;
            } else {
                scale = 0.5f;
            }
            item.x = slot_x;
            item.y = y;
            item.scale = scale;
            item.kind = slot;
            item.depth = 10.0f + state->first;
            command_row_draw_slot_marker(&item, state);
        }
        slot_x += 48;
    }

    resource = sprite_file_find_group(field_menu_sprites2, 0x44);
    resource->x = x + menu->selection_00->selected_14 * 48 + 14;
    resource->y = y + 17;
    sprite_group_draw_quads_state2_default(resource, -4000.0f, state->scale, 1.0f, 1.0f, state->argC, state->arg8, 1);

    resource = sprite_file_find_group(field_menu_sprites2, 0x43);
    resource->x = x + menu->selection_00->selected_14 * 48 + 54;
    resource->y = y + 17;
    sprite_group_draw_quads_state2_default(resource, -4000.0f, state->scale, 1.0f, 1.0f, state->argC, state->arg8, 1);
}
