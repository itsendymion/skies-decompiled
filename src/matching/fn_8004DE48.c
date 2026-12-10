typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
// Byte-offset views of the shared effect, actor, and animation records.
#define FIELD_AT(base, type, offset) (*(type)((u8 *)(base) + (offset)))
#define NULL ((void *)0)

s8 battle_grid_character_at(void *, s32);
s32 battle_object_copy_registry_position(void *, void *);
s32 battle_draw_coloured_line(void *, void *, void *, void *);
s32 battle_model_reference_draw_with_motion(void *, s32, u32, void *, f32);
s32 battle_effect_render_context_init(void *, f32, s32, void *);
s32 battle_effect_attachment_matrix_free(s32, void *, s16, void *);
s32 battle_effect_attachment_matrix_create(s32, void *, s16, void *);
s32 battle_trail_task_spawn_from_payload(void *);
s32 battle_point_transform_optional(void *, void *, u32);
s32 battle_model_record_read_chunk_value(void *, s32 *, u32, s32);
void battle_vector_copy(void *, void *);
f32 battle_distance_3d();
s32 draw_context_pop(s32);
s32 draw_context_push(void *);
void draw_context_init_default(void *);
s32 arena_free_list0_clone();
u32 arena_allocate_tracked(s32);
s32 render_texture_select_list(s32);
s32 memcpy();
extern const f32 lbl_80348700;
extern const f32 lbl_80348704;
extern const f32 lbl_80348708;
extern const f64 lbl_80348710;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Color4 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

typedef struct Owner {
    u8 pad_00[0x10];
    s32 resource_10;
    s16 start_14;
    s16 value_16;
    u8 pad_18[0x04];
    Vec3f position_1C;
    f32 value_28;
    f32 value_2C;
    f32 value_30;
    f32 delta_34;
    f32 delta_38;
    f32 delta_3C;
    f32 step_40;
    f32 step_44;
    f32 step_48;
    s16 range_start_4C;
    s16 range_end_4E;
    s16 flag_frame_50;
    s16 mode_52;
    s16 callback_period_54;
} Owner;

typedef struct Globals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} Globals;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    void *payload_24;
} Task;

extern Globals battle_state;

void battle_command_draqma_hand_task(Task *task) {
    u32 render_context[10];
    Vec3f owner_position;
    Vec3f attachment_position;
    Color4 start_color;
    Color4 end_color;
    f32 other_distance;
    f32 component;
    s16 motion_mode;
    s16 cleanup_mode;
    s16 callback_period;
    s32 state;
    s8 other_index;
    u8 initial_state;
    u8 motion_state;
    u8 visibility;
    void *payload;
    void *control;
    void *actor_state;
    void *other_object;

    initial_state = task->state_19;
    payload = task->payload_24;
    control = FIELD_AT(payload, void **, 0x4C);
    actor_state = FIELD_AT(FIELD_AT(FIELD_AT(control, void **, 4), void **, 0x24), void **, 0x4C);
    state = initial_state;
    if (state == 2) {
        goto state_2;
    }
    if (state < 2) {
        if (state == 0) {
            goto state_0;
        }
        if (state >= 0) {
            goto state_1;
        }
        goto finish;
    } else {
        if (state == 7) {
            goto state_7;
        }
        if (state >= 7) {
            goto finish;
        }
        goto update;
    }

state_0:
    FIELD_AT(task, u8 *, 0x19) = 1U;
state_1:
    battle_effect_attachment_matrix_create(2, FIELD_AT(control, void **, 4),
                FIELD_AT(FIELD_AT(control, void **, 0x1C), s16 *, 0x16), (u8 *)control + 0xC);
    FIELD_AT(task, u8 *, 0x19) = 2U;
    goto finish;

state_2: {
    f32 initial_value;
    f32 scale;

    if ((s16)FIELD_AT(control, s16 *, 0) <
        (s16)FIELD_AT(FIELD_AT(control, void **, 0x1C), s16 *, 0x14)) {
        goto finish;
    }
    FIELD_AT(task, u8 *, 0x19) = 3U;
    if ((u32)FIELD_AT(control, u32 *, 0xC) != 0U) {
        FIELD_AT(control, u32 *, 8) = arena_allocate_tracked(0x40);
        if ((u32)FIELD_AT(control, u32 *, 8) != 0U) {
            memcpy(FIELD_AT(control, void **, 8), FIELD_AT(control, void **, 0xC), 0x40);
        }
    }
    scale = lbl_80348700;
    initial_value = FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x28);
    FIELD_AT(payload, s32 *, 0x28) = (s32)(scale * initial_value);
    initial_value = FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x2C);
    FIELD_AT(payload, s32 *, 0x2C) = (s32)(scale * initial_value);
    initial_value = FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x30);
    FIELD_AT(payload, s32 *, 0x30) = (s32)(scale * initial_value);
    FIELD_AT(payload, f32 *, 0x34) = lbl_80348704;
    FIELD_AT(payload, f32 *, 0x38) = lbl_80348704;
    FIELD_AT(payload, f32 *, 0x3C) = lbl_80348704;
    battle_vector_copy((u8 *)FIELD_AT(control, void **, 0x1C) + 0x1C, (u8 *)payload + 0x1C);
    battle_model_record_read_chunk_value(FIELD_AT(FIELD_AT(payload, void **, 0x10), void **, 8),
                (s32 *)((u8 *)payload + 0xC), 0, FIELD_AT(payload, s16 *, 0x16));
}
update:
    if ((s16)FIELD_AT(control, s16 *, 0) ==
        (s16)FIELD_AT(FIELD_AT(control, void **, 0x1C), s16 *, 0x50)) {
        FIELD_AT(actor_state, s32 *, 0xEC) = (s32)(FIELD_AT(actor_state, s32 *, 0xEC) | 0x20000000);
    }
    motion_mode = FIELD_AT(FIELD_AT(control, void **, 0x1C), s16 *, 0x52);
    switch (motion_mode) {
    case 1:
        FIELD_AT(actor_state, s32 *, 0x1EC) =
            (s32)(FIELD_AT(actor_state, s32 *, 0x1EC) | 0x80000000);
        break;
    case 2:
        FIELD_AT(actor_state, s32 *, 0x1EC) =
            (s32)(FIELD_AT(actor_state, s32 *, 0x1EC) | 0x40000000);
        break;
    }
    if ((void *)FIELD_AT(payload, void **, 0xC) != NULL) {
        f32 current = FIELD_AT(control, f32 *, 0x10);
        f32 one = lbl_80348704;

        current += one;
        FIELD_AT(control, f32 *, 0x10) = current;
        if (FIELD_AT(control, f32 *, 0x10) >=
            ((f32)FIELD_AT(FIELD_AT(payload, void **, 0xC), u32 *, 4) - one)) {
            FIELD_AT(control, f32 *, 0x10) = (f32)lbl_80348708;
        }
    }
    motion_state = FIELD_AT(task, u8 *, 0x19);
    switch ((s32)motion_state) {
    case 3:
        FIELD_AT(payload, f32 *, 0x1C) =
            (f32)(FIELD_AT(payload, f32 *, 0x1C) +
                  FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x34));
        FIELD_AT(payload, f32 *, 0x20) =
            (f32)(FIELD_AT(payload, f32 *, 0x20) +
                  FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x38));
        component = FIELD_AT(payload, f32 *, 0x24);
        FIELD_AT(payload, f32 *, 0x24) =
            (f32)(component + FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x3C));
        break;
    case 4:
        FIELD_AT(payload, f32 *, 0x1C) =
            (f32)(FIELD_AT(payload, f32 *, 0x1C) -
                  FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x34));
        FIELD_AT(payload, f32 *, 0x20) =
            (f32)(FIELD_AT(payload, f32 *, 0x20) -
                  FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x38));
        component = FIELD_AT(payload, f32 *, 0x24);
        FIELD_AT(payload, f32 *, 0x24) =
            (f32)(component - FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x3C));
        FIELD_AT(control, s16 *, 0x14) = (s16)(FIELD_AT(control, s16 *, 0x14) - 1);
        if ((s16)FIELD_AT(control, s16 *, 0x14) <= 1) {
            FIELD_AT(actor_state, s32 *, 0xEC) =
                (s32)(FIELD_AT(actor_state, s32 *, 0xEC) & 0xDFFFFFFF);
            FIELD_AT(task, u8 *, 0x19) = 6U;
        }
        break;
    case 5: {
        Owner *owner = FIELD_AT(control, Owner **, 0x1C);
        s16 range_end;
        s16 frame;
        s16 range_start;

        range_start = owner->range_start_4C;
        range_end = owner->range_end_4E;

        if ((range_start == range_end) ||
            ((frame = FIELD_AT(control, s16 *, 0), ((range_end > frame) != 0)) &&
             (range_start <= frame))) {
            component = lbl_80348700;
            FIELD_AT(payload, s32 *, 0x28) =
                (s32)(FIELD_AT(payload, s32 *, 0x28) + (s32)(component * owner->step_40));
            FIELD_AT(payload, s32 *, 0x2C) =
                (s32)(FIELD_AT(payload, s32 *, 0x2C) +
                      (s32)(component * FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x44)));
            FIELD_AT(payload, s32 *, 0x30) =
                (s32)(FIELD_AT(payload, s32 *, 0x30) +
                      (s32)(component * FIELD_AT(FIELD_AT(control, void **, 0x1C), f32 *, 0x48)));
        }
        FIELD_AT(control, s16 *, 0x16) = (s16)(FIELD_AT(control, s16 *, 0x16) - 1);
        if (FIELD_AT(control, s16 *, 0x16) <= 0) {
            if ((s16)FIELD_AT(control, s16 *, 0) >=
                (s16)FIELD_AT(FIELD_AT(control, void **, 0x1C), s16 *, 0x50)) {
                FIELD_AT(task, u8 *, 0x19) = 4U;
            } else {
                FIELD_AT(control, s16 *, 0x16) = 0;
            }
        }
        break;
    }
    case 6:
        FIELD_AT(task, u8 *, 0x19) = 7U;
        cleanup_mode = FIELD_AT(FIELD_AT(control, void **, 0x1C), s16 *, 0x52);
        switch (cleanup_mode) {
        case 1:
            FIELD_AT(actor_state, s32 *, 0x1EC) =
                (s32)(FIELD_AT(actor_state, s32 *, 0x1EC) & 0x7FFFFFFF);
            break;
        case 2:
            FIELD_AT(actor_state, s32 *, 0x1EC) =
                (s32)(FIELD_AT(actor_state, s32 *, 0x1EC) & 0xBFFFFFFF);
            break;
        }
        break;
    }
    draw_context_init_default(&render_context);
    visibility = FIELD_AT(payload, u8 *, 0x44);
    {
        f32 render_zero = lbl_80348704;
        s32 resource = FIELD_AT(FIELD_AT(control, void **, 0x1C), s32 *, 0x10);
        battle_effect_render_context_init(&render_context, render_zero, resource, (u8 *)payload + 0x44);
    }
    if (draw_context_push(&render_context) != 0) {
        render_texture_select_list(FIELD_AT(payload, s32 *, 8));
        battle_model_reference_draw_with_motion(payload, -1, FIELD_AT(control, u32 *, 8), FIELD_AT(payload, void **, 0xC),
                    FIELD_AT(control, f32 *, 0x10));
        draw_context_pop(0);
    }
    FIELD_AT(payload, u8 *, 0x44) = visibility;
    if ((u8)FIELD_AT(task, u8 *, 0x19) == 3) {
        battle_object_copy_registry_position(FIELD_AT(control, void **, 4), &attachment_position);
        battle_point_transform_optional((u8 *)payload + 0x1C, &owner_position, FIELD_AT(control, u32 *, 8));
        other_index = battle_grid_character_at(&owner_position, 0);
        other_object = FIELD_AT(control, void **, 4);
        other_distance = battle_distance_3d((u8 *)FIELD_AT(other_object, void **, 0x24) + 0x1C,
                                     &attachment_position, other_object);
        owner_position.y = lbl_80348708;
        if ((other_distance <
             battle_distance_3d((u8 *)FIELD_AT(FIELD_AT(control, void **, 4), void **, 0x24) + 0x1C,
                         &owner_position)) ||
            (other_index == (s8)FIELD_AT(actor_state, u8 *, 4))) {
            FIELD_AT(control, s16 *, 0x16) = 0x1E;
            FIELD_AT(task, u8 *, 0x19) = 5U;
        }
        FIELD_AT(control, s16 *, 0x14) = (s16)(FIELD_AT(control, s16 *, 0x14) + 1);
    }
    battle_point_transform_optional((u8 *)payload + 0x1C, &owner_position, FIELD_AT(control, u32 *, 8));
    battle_point_transform_optional((u8 *)FIELD_AT(control, void **, 0x1C) + 0x1C, &attachment_position,
                FIELD_AT(control, u32 *, 0xC));
    start_color.r = 0xFF;
    start_color.g = 0;
    start_color.b = 0;
    start_color.a = 0;
    end_color.r = 0;
    end_color.g = 0;
    end_color.b = 0;
    end_color.a = 0;
    battle_draw_coloured_line(&owner_position, &attachment_position, &start_color, &end_color);
    callback_period = FIELD_AT(FIELD_AT(control, void **, 0x1C), s16 *, 0x54);
    if ((callback_period != 0) && ((FIELD_AT(control, s16 *, 0x18) % callback_period) == 0)) {
        battle_trail_task_spawn_from_payload(task);
    }
    FIELD_AT(control, s16 *, 0x18) = (s16)(FIELD_AT(control, s16 *, 0x18) + 1);
    goto finish;

state_7:
    if ((u32)FIELD_AT(control, u32 *, 8) != 0U) {
        arena_free_list0_clone(FIELD_AT(control, void **, 8));
    }
    battle_effect_attachment_matrix_free(2, FIELD_AT(control, void **, 4),
                FIELD_AT(FIELD_AT(control, void **, 0x1C), s16 *, 0x16), (u8 *)control + 0xC);
    arena_free_list0_clone(control);
    FIELD_AT(task, u8 *, 0x18) = (u8)(FIELD_AT(task, u8 *, 0x18) | 0x40);
    battle_state.pending_1C4--;
    return;

finish:
    FIELD_AT(control, s16 *, 0) = (s16)(FIELD_AT(control, s16 *, 0) + 1);
}
