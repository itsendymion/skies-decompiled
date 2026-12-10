typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Choice {
    u32 type;
    s8 index;
} Choice;

typedef struct Data {
    int active;
    int kind;
    u8 animation[0xB4];
    Choice *choice;
} Data;

typedef struct Object {
    u8 pad[0x18];
    u8 flags;
    u8 state;
    u8 pad1a[0xA];
    Data *data;
} Object;

typedef struct State {
    u8 pad[0x18];
    s16 ids[8];
} State;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern int reset_in_progress;

extern void node_panel_record_step(void *animation);
extern void panel_record_update_corners(void *animation);
struct Fn80199BC4Menu;
extern void menu_node_draw_sprite_layers(struct Fn80199BC4Menu *menu);
extern void menu_node_free_record(Data *data);
extern void ship_status_draw_line(Data *data);
extern void ship_status_draw_panel(Data *data);
extern void crew_stat_panel_draw_second(Data *data);
extern void ship_accessory_draw_row(Data *data, int id);
extern void status_draw_four_value_row(Data *data, int id);
extern void ship_part_draw_row(Data *data, int id);
extern void ship_part_draw_stat_columns(Data *data, int id);
extern int equipment_page_selected_id(void);
extern void field_menu_draw_selection_marker(Data *data);
extern void crew_stat_panel_draw_ship_part_preview(Data *data);
extern void crew_stat_panel_draw_part_preview(Data *data);
extern void crew_stat_panel_draw(Data *data);

static inline void DrawIndexed(Data *data)
{
    Choice *current = data->choice;
    State *state = *(State **)(menu_screen_table + 4);

    if (current->index >= 0 && current->index <= 4) {
        ship_part_draw_row(data, state->ids[current->index]);
        ship_part_draw_stat_columns(data, state->ids[current->index]);
    } else if (current->index >= 5 && current->index <= 7) {
        ship_accessory_draw_row(data, state->ids[current->index]);
        status_draw_four_value_row(data, state->ids[current->index]);
    }
}

static inline void DrawCurrent(Data *data)
{
    int index = equipment_page_selected_id();

    ship_part_draw_row(data, index);
    ship_part_draw_stat_columns(data, index);
}

static inline void DrawSelected(Data *data)
{
    short index;

    if (data->kind == 0x70) {
        index = (*(State **)(menu_screen_table + 4))->ids[*(int *)(menu_page_records + 0x52C)];
        ship_part_draw_row(data, index);
        ship_part_draw_stat_columns(data, index);
    } else {
        DrawCurrent(data);
        field_menu_draw_selection_marker(data);
    }
}

static inline void DrawMode8(Data *data)
{
    equipment_page_selected_id();
    if (data->kind == 0x72) {
        crew_stat_panel_draw_second(data);
    } else {
        crew_stat_panel_draw_ship_part_preview(data);
        field_menu_draw_selection_marker(data);
    }
}

static inline void DrawAlternate(Data *data)
{
    int index = equipment_page_selected_id();

    ship_accessory_draw_row(data, index);
    status_draw_four_value_row(data, index);
}

static inline void DrawMode14(Data *data)
{
    if (data->kind == 0x76) {
        crew_stat_panel_draw_second(data);
    } else {
        crew_stat_panel_draw_part_preview(data);
        field_menu_draw_selection_marker(data);
    }
}

void status_equipment_panel_run(Object *object)
{
    void *animation = object->data->animation;
    Choice *choice = object->data->choice;

    if (reset_in_progress != 0) {
        object->state = 0xFF;
    }
    switch (object->state) {
    case 0:
    case 0xFE:
        object->state = 1;
    case 1:
        node_panel_record_step(animation);
        panel_record_update_corners(animation);
        if (object->data->active == 1) {
            menu_node_draw_sprite_layers((struct Fn80199BC4Menu *)object->data);
            switch (choice->type) {
            case 0:
                ship_status_draw_line(object->data);
                break;
            case 1:
            case 3:
                ship_status_draw_panel(object->data);
                break;
            case 2:
            case 4:
                crew_stat_panel_draw_second(object->data);
                break;
            case 5:
            case 6:
                DrawIndexed(object->data);
                break;
            case 7:
                DrawSelected(object->data);
                break;
            case 8:
                DrawMode8(object->data);
                break;
            case 9:
                DrawCurrent(object->data);
                break;
            case 10:
                DrawAlternate(object->data);
                break;
            case 13:
            case 14:
                DrawMode14(object->data);
                break;
            case 15:
            case 16:
                crew_stat_panel_draw(object->data);
                break;
            }
        }
        break;
    case 100:
        object->state = 0xFF;
        break;
    case 0xFF:
        menu_node_free_record(object->data);
        object->flags |= 0x40;
        break;
    }
}
