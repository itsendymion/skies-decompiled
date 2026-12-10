typedef float f32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct E664Payload {
    f32 value_00;
    char pad_04[0x0C];
    f32 x_10;
    f32 y_14;
    f32 z_18;
    f32 w_1C;
    char pad_20[0x20];
    int mode_40;
    void *callback_44;
    f32 callback_value_48;
    void *callback_4C;
    int flags_50;
} E664Payload;

typedef struct E664Auxiliary {
    u32 pad_00;
    u32 limit;
} E664Auxiliary;

typedef struct E664Inner {
    void *object;
    char pad_04[4];
    u32 flags_08;
    E664Auxiliary *auxiliary;
    void *resource;
    char pad_14[2];
    s16 record_index;
    s16 kind_18;
    char pad_1A[2];
    f32 x_1C;
    f32 y_20;
    f32 z_24;
    u32 rotation[3];
    f32 scale_x_34;
    f32 scale_y_38;
    f32 scale_z_3C;
    char pad_40[4];
    u8 mode_44;
    char pad_45[7];
    E664Payload *payload;
} E664Inner;

typedef struct E664Task {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0x0A];
    E664Inner *inner;
} E664Task;

typedef struct E664Record {
    u32 words[3];
    f32 values[4];
    u32 tail[3];
} E664Record;

extern const f32 lbl_80348138;
extern const f32 lbl_80348140;
extern f32 lbl_8034813C;
extern double lbl_80348158;

typedef struct E664Global {
    u16 id;
    char pad_02[6];
    u32 flags;
    u32 *limit;
    char pad_10[8];
    s16 mode;
    char pad_1A[2];
    f32 value;
} E664Global;

extern E664Global battle_stage_state;

extern void draw_context_init_default(E664Record *record);
extern int battle_model_fade_channel_step(void *task, int mode);
extern int battle_stage_edge_approach_factor(void *value, void *out, int mode);
extern void battle_model_tree_fade_vertex_alpha(void *a, void *b, f32 t);
extern void battle_object_submit_glow(void *state);
extern int draw_context_push(const E664Record *record);
extern int battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(int value);
extern void battle_render_mode_from_scene(void);
extern int render_texture_select_list(u32 value);
extern void battle_stage_object_draw(void *value);
extern void battle_stage_object_draw_animated(void *value, f32 amount);
extern void draw_context_pop(const E664Record *record);
extern void fog_turn_off(void);

void battle_stage_draw_animated(E664Task *task) {
    E664Inner *inner;
    E664Payload *payload;
    E664Record record;
    f32 zero;
    int active;

    inner = task->inner;
    payload = inner->payload;

    switch (task->state) {
    case 0:
        task->state = 1;
        *(f32 *)((char *)payload + 0x0C) = lbl_80348140;
        goto done;
    case 1:
        task->state = 2;
        goto done;
    default:
        break;
    }

    draw_context_init_default(&record);
    inner->mode_44 = 2;
    zero = lbl_80348140;
    record.words[0] |= 0x800;
    record.words[2] |= 0x300;
    if (zero != payload->x_10) {
        record.words[2] |= 0x800;
    }

    active = battle_model_fade_channel_step(task, 0);
    record.values[0] = payload->x_10;
    record.values[1] = payload->y_14;
    record.values[2] = payload->z_18;
    record.values[3] = payload->w_1C;
    if ((battle_stage_state.flags & 0x01000000) == 0) {
        if (battle_stage_state.flags & 0x08000000) {
            payload->mode_40 = 1;
            payload->callback_44 = *(void **)((char *)&battle_stage_state + 0x18);
            payload->callback_value_48 = *(f32 *)((char *)&battle_stage_state + 0x1C);
        } else {
            payload->mode_40 = 0;
            payload->callback_value_48 = lbl_80348140;
        }
        if (payload->flags_50 & 0x40000000) {
        if (lbl_80348140 == payload->x_10) {
            if (payload->flags_50 & 0x20000000) {
                battle_model_tree_fade_vertex_alpha(payload->callback_4C, inner->object, payload->x_10);
                payload->flags_50 &= 0xDFFFFFFF;
            }
        } else if (payload->x_10 < lbl_80348140 && payload->x_10 > lbl_80348138) {
            battle_model_tree_fade_vertex_alpha(payload->callback_4C, inner->object, payload->x_10);
            payload->flags_50 |= 0x20000000;
        }
        }
    }

    if (payload->x_10 <= lbl_80348138) {
        active = 0;
    }
    if (payload->mode_40 != 0 && active == 1) {
        battle_object_submit_glow(&payload->x_10);
    }
    if (active == 1 && draw_context_push(&record)) {
        active = battle_render_get_secondary_mode();
        battle_render_mode_from_scene();
        render_texture_select_list(inner->flags_08);
        if (inner->kind_18 == 6) {
            battle_stage_object_draw(&inner->object);
        } else if (inner->kind_18 == 8) {
            if (battle_stage_state.id == 6) {
                battle_render_set_secondary_mode(0x5000);
            }
            battle_stage_object_draw_animated(inner, payload->value_00);
            payload->value_00 += lbl_8034813C;
            if (payload->value_00 >= (f32)inner->auxiliary->limit) {
                payload->value_00 -= (f32)inner->auxiliary->limit;
            }
        } else if (inner->kind_18 == 0x10) {
            battle_stage_object_draw_animated(inner, payload->value_00);
            if (payload->value_00 < (f32)inner->auxiliary->limit - lbl_8034813C) {
                payload->value_00 += lbl_8034813C;
            }
        }
        battle_render_set_secondary_mode(active);
        draw_context_pop(&record);
    }

done:
    fog_turn_off();
}
