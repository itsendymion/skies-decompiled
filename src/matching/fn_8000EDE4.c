typedef float f32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct EDE4Payload {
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
} EDE4Payload;

typedef struct EDE4Auxiliary {
    u32 pad_00;
    u32 limit;
} EDE4Auxiliary;

typedef struct EDE4Inner {
    void *object;
    char pad_04[4];
    u32 flags_08;
    EDE4Auxiliary *auxiliary;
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
    EDE4Payload *payload;
} EDE4Inner;

typedef struct EDE4Task {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0x0A];
    EDE4Inner *inner;
} EDE4Task;

typedef struct EDE4Record {
    u32 words[3];
    f32 values[4];
    u32 tail[3];
} EDE4Record;

extern const f32 lbl_80348138;
extern const f32 lbl_80348140;
extern double lbl_80348158;

typedef struct EDE4Global {
    u16 id;
    char pad_02[6];
    u32 flags;
    u32 *limit;
    char pad_10[8];
    s16 mode;
    char pad_1A[2];
    f32 value;
} EDE4Global;

extern EDE4Global battle_stage_state;

extern void draw_context_init_default(EDE4Record *record);
extern int battle_model_fade_channel_step(void *task, int mode);
extern int battle_stage_edge_approach_factor(void *value, void *out, int mode);
extern void battle_model_tree_fade_vertex_alpha(void *a, void *b, f32 t);
extern void battle_object_submit_glow(void *state);
extern int draw_context_push(const EDE4Record *record);
extern int battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(int value);
extern void battle_render_mode_from_scene(void);
extern int render_texture_select_list(u32 value);
extern void battle_stage_object_draw(void *value);
extern void battle_stage_object_draw_animated(void *value, f32 amount);
extern void draw_context_pop(const EDE4Record *record);
extern void fog_turn_off(void);

void battle_stage_draw_fixed_mode(EDE4Task *task) {
    EDE4Inner *inner;
    EDE4Payload *payload;
    EDE4Record record;
    f32 zero;
    int active;
    int saved_mode;
    u8 restore_mode = 0;

    inner = task->inner;
    payload = inner->payload;

    switch (task->state) {
    case 0:
        task->state = 1;
        *(f32 *)((char *)payload + 0x0C) = lbl_80348140;
        return;
    case 1:
        task->state = 2;
        return;
    default:
        break;
    }

    draw_context_init_default(&record);
    record.words[0] |= 0x800;
    if (inner->mode_44 == 2) {
        restore_mode = 1;
        record.words[2] |= 0x200;
        if (lbl_80348140 != payload->x_10) record.words[2] |= 0x800;
        inner->mode_44 = 0;
    } else {
        record.words[1] &= 0xFFFFF8FF;
        if (lbl_80348140 != payload->x_10) record.words[2] |= 0x800;
    }

    active = battle_model_fade_channel_step(task, 0);
    if ((battle_stage_state.flags & 0x01000000) == 0) {
        if (battle_stage_state.flags & 0x08000000) {
            payload->mode_40 = 1;
            payload->callback_44 = *(void **)((char *)&battle_stage_state + 0x18);
            payload->callback_value_48 = *(f32 *)((char *)&battle_stage_state + 0x1C);
        } else {
            payload->mode_40 = 0;
            payload->callback_value_48 = lbl_80348140;
        }
    }

    record.values[0] = payload->x_10;
    record.values[1] = payload->y_14;
    record.values[2] = payload->z_18;
    record.values[3] = payload->w_1C;
    if (payload->x_10 <= lbl_80348138) {
        active = 0;
    }
    if (payload->mode_40 != 0 && active == 1) {
        battle_object_submit_glow(&payload->x_10);
    }
    saved_mode = battle_render_get_secondary_mode();
    battle_render_mode_from_scene();
    if (active == 1 && draw_context_push(&record)) {
        render_texture_select_list(inner->flags_08);
        if (inner->kind_18 == 1) {
            battle_stage_object_draw(inner);
        } else if (inner->kind_18 == 7) {
            battle_stage_object_draw_animated(inner, payload->value_00);
            payload->value_00 += 1.0f;
            if (payload->value_00 >= (f32)inner->auxiliary->limit) {
                payload->value_00 -= (f32)inner->auxiliary->limit;
            }
        } else if (inner->kind_18 == 0xF) {
            battle_stage_object_draw_animated(inner, payload->value_00);
            if (payload->value_00 < (f32)inner->auxiliary->limit - 1.0f) {
                payload->value_00 += 1.0f;
            }
        }
        draw_context_pop(&record);
    }

    battle_render_set_secondary_mode(saved_mode);
    fog_turn_off();
    if (restore_mode == 1) inner->mode_44 = 2;
}
