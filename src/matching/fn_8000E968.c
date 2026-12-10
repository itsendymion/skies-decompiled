typedef float f32;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct E968Payload {
    f32 value_00;
    char pad_04[0x08];
    f32 value_0C;
    f32 x_10;
    f32 y_14;
    f32 z_18;
    f32 w_1C;
    char pad_20[0x20];
    int mode_40;
    void *callback_44;
    f32 callback_value_48;
} E968Payload;

typedef struct E968Auxiliary {
    u32 pad_00;
    u32 limit;
} E968Auxiliary;

typedef struct E968Position {
    char pad_00[8];
    f32 x_08;
    f32 y_0C;
    f32 z_10;
} E968Position;

typedef struct E968Object {
    char pad_00[8];
    f32 x_08;
    f32 y_0C;
    f32 z_10;
    char pad_14[0x18];
    E968Position *parent_2C;
} E968Object;

typedef struct E968Inner {
    E968Object *object;
    char pad_04[4];
    void *resource_08;
    E968Auxiliary *auxiliary;
    char pad_10[8];
    s16 kind_18;
    char pad_1A[2];
    f32 x_1C;
    f32 y_20;
    f32 z_24;
    char pad_28[0x1C];
    u8 mode_44;
    char pad_45[7];
    E968Payload *payload;
} E968Inner;

typedef struct E968Task {
    char pad_00[0x19];
    u8 state;
    char pad_1A[0x0A];
    E968Inner *inner;
} E968Task;

typedef struct E968Record {
    u32 words[3];
    f32 values[4];
    u32 tail[3];
} E968Record;

typedef struct E968Vector {
    f32 x;
    f32 y;
    f32 z;
} E968Vector;

/* Matching-only stack grouping: retail stores the selected pointer at sp+0x0C
 * and the intermediate world vector at sp+0x10..0x18. The lookup callee
 * receives only &position and never writes world. These vector stores are
 * retained layout evidence, not an expanded callee output contract. */
typedef struct E968Lookup {
    E968Position *position;
    E968Vector world;
} E968Lookup;

typedef struct E968Global {
    u16 id;
    char pad_02[6];
    u32 flags;
    char pad_0C[0xC];
    void *callback_18;
    f32 value_1C;
} E968Global;

extern E968Global battle_stage_state;
extern const f32 lbl_80348140;
extern f32 lbl_8034813C;

extern void draw_context_init_default(E968Record *record);
extern int battle_model_fade_channel_step(void *task, s16 mode);
extern int battle_object_operation_return_one(E968Object *object, E968Position **out);
extern int battle_stage_edge_approach_factor(E968Vector *target, f32 *out, u8 mode);
extern void battle_object_submit_glow(void *state);
extern int draw_context_push(const E968Record *record);
extern int battle_render_get_secondary_mode(void);
extern void battle_render_set_secondary_mode(int value);
extern int render_texture_select_list(void *value);
extern void battle_stage_object_draw(void *value);
extern void battle_stage_object_draw_animated(void *value, f32 amount);
extern int draw_context_pop(E968Record *record);
extern void fog_turn_off(void);

static inline u8 hit_mode(s16 kind)
{
    if (kind == 0xD) {
        return 4;
    }
    if (kind <= 5) {
        return (u8)(kind - 2);
    }
    return (u8)(kind - 0x11);
}

void battle_stage_draw_collision_faded(E968Task *task)
{
    E968Inner *inner;
    E968Payload *payload;
    E968Record record;
    E968Vector target;
    E968Vector world;
    E968Position *node;
    E968Vector *view;
    f32 out;
    int active;
    int mask;
    u8 was_open;
    int hit;
    u16 id;

    was_open = 0;
    hit = 0;
    inner = task->inner;
    payload = inner->payload;

    switch (task->state) {
    case 0:
        task->state = 1;
        payload->value_0C = lbl_80348140;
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
        was_open = 1;
        record.words[2] |= 0x200;
        if (lbl_80348140 != payload->x_10) {
            record.words[2] |= 0x800;
        }
        inner->mode_44 = 0;
    } else {
        record.words[1] &= 0xFFFFF8FF;
        if (lbl_80348140 != payload->x_10) {
            record.words[2] |= 0x800;
        }
    }

    active = battle_model_fade_channel_step(task, 1);
    if ((battle_stage_state.flags & 0x01000000) == 0) {
        if (battle_stage_state.flags & 0x08000000) {
            payload->mode_40 = 1;
            payload->callback_44 = battle_stage_state.callback_18;
            payload->callback_value_48 = battle_stage_state.value_1C;
        } else {
            payload->mode_40 = 0;
            payload->callback_value_48 = lbl_80348140;
        }
    }

    if ((battle_stage_state.flags & 0x04000000) == 0) {
        /* Retail stores world to the stack but schedules the node loads across those
         * stores: world is read through a non-escaping view (standing allowance). */
        view = &world;
        battle_object_operation_return_one(inner->object, &node);
        world.x = inner->object->parent_2C->x_08 + (inner->x_1C + inner->object->x_08);
        world.y = inner->object->parent_2C->y_0C + (inner->y_20 + inner->object->y_0C);
        world.z = inner->object->parent_2C->z_10 + (inner->z_24 + inner->object->z_10);
        target.x = node->x_08 + view->x;
        target.y = node->y_0C + view->y;
        target.z = node->z_10 + view->z;
        if (battle_stage_edge_approach_factor(&target, &out, hit_mode(inner->kind_18)) != 0) {
            hit = 1;
            if ((battle_stage_state.flags & 0x01000000) == 0) {
                if (battle_stage_state.flags & 0x40000000) {
                    if (out < payload->x_10) {
                        payload->x_10 = out;
                        battle_stage_state.flags &= 0xBFFFFFFF;
                    }
                } else {
                    payload->x_10 = out;
                }
            }
            payload->x_10 = out;
            if (payload->x_10 <= -1.0f) {
                payload->x_10 = -1.0f;
                active = 0;
            }
        } else {
            payload->x_10 = lbl_80348140;
        }
    }

    record.values[0] = payload->x_10;
    record.values[1] = payload->y_14;
    record.values[2] = payload->z_18;
    record.values[3] = payload->w_1C;
    if (payload->x_10 <= -1.0f) {
        active = 0;
    }
    if (payload->mode_40 != 0 && active == 1) {
        battle_object_submit_glow(&payload->x_10);
    }
    if (active == 1 && draw_context_push(&record)) {
        render_texture_select_list(inner->resource_08);
        mask = battle_render_get_secondary_mode();
        if (hit == 0) {
            id = battle_stage_state.id;
            if (id == 0xF || id == 0x10 || id == 0x1A || id == 0x1F) {
                battle_render_set_secondary_mode(0x08004000);
            } else if (id == 3) {
                battle_render_set_secondary_mode(0x08200000);
            } else if (id == 0x1E) {
                battle_render_set_secondary_mode(0x10008000);
            } else {
                battle_render_set_secondary_mode(0x08000000);
            }
        } else {
            battle_render_set_secondary_mode(0x80004000);
        }
        if (inner->auxiliary == 0) {
            battle_stage_object_draw(inner);
        } else {
            battle_render_set_secondary_mode(0x08000000);
            id = *(u16 *)&battle_stage_state;
            if ((id != 0x82 && id != 0x80 && (u16)(id - 0x92) > 2 && id != 0x49 && id != 0x95) || hit == 0) {
                battle_stage_object_draw_animated(inner, payload->value_00);
                payload->value_00 += lbl_8034813C;
                if (payload->value_00 >= (f32)inner->auxiliary->limit) {
                    payload->value_00 -= (f32)inner->auxiliary->limit;
                }
            }
        }
        battle_render_set_secondary_mode(mask);
        draw_context_pop(&record);
    }
    fog_turn_off();
    if (was_open == 1) {
        inner->mode_44 = 2;
    }
}
