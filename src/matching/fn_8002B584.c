typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x72];
    s16 table_index;
    void *table;
    u8 pad78[0x180];
    s16 state;
} BattleDrawSlotPanelsObject;

typedef struct {
    u8 pad0[0x100];
    u8 color0;
    u8 pad101[0xF];
    void *color_table;
} BattleDrawSlotPanelsRecord;

typedef struct {
    u32 words[10];
} BattleDrawSlotPanelsContext;

extern s16 battle_slot_characters[];
extern BattleDrawSlotPanelsObject *battle_status_windows[];
extern BattleDrawSlotPanelsRecord *battle_members[];
extern u32 battle_slot_panel_texts[];
extern u32 battle_slot_panel_colors[][2];
extern void *status_window_textures;

extern const float lbl_803484CC;
extern const float lbl_803484D4;
extern const float lbl_803484D0;
extern const float lbl_803484F0;
extern const float lbl_80348508;
extern const float lbl_8034850C;
extern const float lbl_80348510;
extern const float lbl_80348514;
extern const float lbl_80348518;
extern const float lbl_8034851C;
extern const float lbl_80348520;
extern const float lbl_80348524;
extern const float lbl_80348528;
extern const float lbl_8034852C;
extern const float lbl_80348530;
extern const float lbl_80348534;
extern const float lbl_80348538;
extern const float lbl_8034853C;
extern const float lbl_80348540;

extern void draw_context_init_default(void *context);
extern int draw_context_push(void *context);
extern int draw_context_pop(void *context);
extern float screen_depth_map_range(float value);
extern s16 battle_texture_find_by_prefix(void *table, signed char *text);
extern void battle_texture_list_select_clamped(void *table, s16 index);
extern void render_texture_select_list(void *table);
extern void battle_draw_textured_quad(float *arg0, float *arg1, u32 color, float depth);

void battle_draw_slot_panels(int alternate)
{
    BattleDrawSlotPanelsContext context;
    float draw[4];
    float vertices[8];
    float step;
    float third;
    float middle;
    int selected;
    s16 *kind_ptr;
    BattleDrawSlotPanelsObject **object_ptr;
    BattleDrawSlotPanelsRecord **record_ptr;
    int i;
    int limit;
    int start;
    u32 *text;

    draw_context_init_default(&context);
    if (draw_context_push(&context) == 0) {
        return;
    }

    if (alternate == 0) {
        start = 0;
        limit = 4;
    } else {
        start = 4;
        limit = 12;
    }

    kind_ptr = battle_slot_characters + start;
    object_ptr = battle_status_windows + start;
    record_ptr = battle_members + start;

    draw[0] = lbl_8034850C;
    step = lbl_803484D0;
    text = battle_slot_panel_texts;
    for (i = start; i < limit; kind_ptr++, object_ptr++, record_ptr++, i++) {
        int color_index;

        if (*kind_ptr == -1) {
            continue;
        }

        draw[0] += step;

        if ((*object_ptr)->state == 1 || (*object_ptr)->state == 3) {
            draw[2] = lbl_80348510;
            draw[1] = lbl_80348514 + draw[0];
            if (i < 4) {
                step = lbl_80348518;
            } else {
                step = lbl_8034851C;
            }

            if (*kind_ptr == -3) {
                continue;
            }

            vertices[0] = lbl_803484D0;
            third = lbl_80348520;
            vertices[1] = lbl_803484D0;
            middle = lbl_803484D4;
            vertices[2] = lbl_803484D0;
            vertices[3] = lbl_80348508;
            vertices[4] = lbl_80348508;
            vertices[5] = lbl_803484D0;
            vertices[6] = lbl_80348508;
            vertices[7] = lbl_80348508;
            selected = battle_texture_find_by_prefix(status_window_textures, (signed char *)text[3]);
        } else {
            draw[2] = lbl_80348524;
            draw[1] = lbl_803484CC + draw[0];
            step = lbl_80348528;
            if (*kind_ptr == -3) {
                continue;
            }

            third = lbl_8034852C;
            vertices[0] = lbl_80348520;
            middle = lbl_80348530;
            vertices[1] = lbl_803484D0;
            vertices[2] = lbl_80348520;
            vertices[3] = lbl_8034852C;
            vertices[4] = lbl_80348534;
            vertices[5] = lbl_803484D0;
            vertices[6] = lbl_80348534;
            vertices[7] = lbl_8034852C;
            selected = battle_texture_find_by_prefix(status_window_textures, (signed char *)text[4]);
        }

        draw[3] = lbl_80348538;
        if (*kind_ptr == -2) {
            render_texture_select_list(status_window_textures);
            battle_texture_list_select_clamped(status_window_textures,
                        battle_texture_find_by_prefix(status_window_textures, (signed char *)text[2]));
            battle_draw_textured_quad(draw, vertices, 0xFEFFFFFF, screen_depth_map_range(lbl_8034853C));
        }

        render_texture_select_list(status_window_textures);
        battle_texture_list_select_clamped(status_window_textures, selected);

        if (alternate == 0) {
            color_index = *(s8 *)&(*record_ptr)->color0;
        } else {
            color_index = *(s8 *)((char *)(*record_ptr)->color_table + 0x17);
        }
        if (color_index > 5 || color_index < 0) {
            color_index = 5;
        }

        {
            u32 color;

            if (*kind_ptr == -2) {
                color = battle_slot_panel_colors[color_index][0];
            } else {
                color = battle_slot_panel_colors[color_index][1];
            }

            vertices[0] = lbl_803484D0;
            vertices[1] = lbl_803484D0;
            vertices[2] = lbl_803484D0;
            vertices[3] = middle;
            vertices[4] = middle;
            vertices[5] = lbl_803484D0;
            vertices[6] = middle;
            vertices[7] = middle;
            battle_draw_textured_quad(draw, vertices, color, screen_depth_map_range(lbl_80348540));
        }

        if (*object_ptr != 0) {
            if ((*object_ptr)->table != 0) {
                render_texture_select_list((*object_ptr)->table);
                battle_texture_list_select_clamped((*object_ptr)->table, (*object_ptr)->table_index);
            } else {
                render_texture_select_list(battle_status_windows[0]->table);
                battle_texture_list_select_clamped(battle_status_windows[0]->table, battle_status_windows[0]->table_index);
            }
        } else {
            render_texture_select_list(battle_status_windows[0]->table);
            battle_texture_list_select_clamped(battle_status_windows[0]->table, battle_status_windows[0]->table_index);
        }

        {
            u32 color;

            color = 0xFFFFFFFF;
            if (*kind_ptr == -2)
                color = 0xFE808080;
            vertices[0] = lbl_803484D0;
            vertices[1] = lbl_803484D0;
            vertices[2] = lbl_803484D0;
            vertices[3] = third;
            vertices[4] = third;
            vertices[5] = lbl_803484D0;
            vertices[6] = third;
            vertices[7] = third;
            battle_draw_textured_quad(draw, vertices, color, screen_depth_map_range(lbl_803484F0));
        }
    }

    draw_context_pop(0);
}
