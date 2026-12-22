typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleCommandSweepingHitAreaTaskColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} BattleCommandSweepingHitAreaTaskColor;

typedef struct BattleCommandSweepingHitAreaTaskConfig {
    u8 pad_00[6];
    s16 flags_06;
    u8 pad_08[8];
    s32 flags_10;
    s16 start_14;
    s16 limit_16;
    s16 kind_18;
    u8 pad_1A[2];
    Vec3f origin_1C;
    f32 speed_28;
    u32 flags_2C;
    f32 scale_30;
} BattleCommandSweepingHitAreaTaskConfig;

typedef struct BattleCommandSweepingHitAreaTaskActor {
    s8 id_00;
    u8 pad_01[0x59];
    s8 target_5A;
    u8 pad_5B[0x91];
    u32 flags_EC;
    u8 pad_F0[0x64];
    void *model_154;
} BattleCommandSweepingHitAreaTaskActor;

typedef struct BattleCommandSweepingHitAreaTaskInner {
    u8 pad_00[0x4C];
    BattleCommandSweepingHitAreaTaskActor *actor_4C;
} BattleCommandSweepingHitAreaTaskInner;

typedef struct BattleCommandSweepingHitAreaTaskObject {
    u8 pad_00[0x24];
    BattleCommandSweepingHitAreaTaskInner *inner_24;
} BattleCommandSweepingHitAreaTaskObject;

typedef struct BattleCommandSweepingHitAreaTaskPayload {
    u16 tick_00;
    u8 pad_02[2];
    BattleCommandSweepingHitAreaTaskObject *object_04;
    void *controller_08;
    s8 seen_0C[14];
    s16 x_1A;
    s16 y_1C;
    u8 pad_1E[2];
    Vec3f ends_20[2];
    Vec3f velocity_38;
    BattleCommandSweepingHitAreaTaskConfig *config_44;
} BattleCommandSweepingHitAreaTaskPayload;

typedef struct BattleCommandSweepingHitAreaTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandSweepingHitAreaTaskPayload *payload_24;
} BattleCommandSweepingHitAreaTaskTask;

typedef struct BattleCommandSweepingHitAreaTaskGrid {
    u8 pad_000[0x1C4];
    s32 count_1C4;
    u8 pad_1C8[4];
    u32 flags_1CC;
} BattleCommandSweepingHitAreaTaskGrid;

typedef struct BattleCommandSweepingHitAreaTaskDebug {
    u8 pad_00[0x3C];
    u32 flags_3C;
} BattleCommandSweepingHitAreaTaskDebug;

typedef struct BattleCommandSweepingHitAreaTaskDebugOwner {
    u8 pad_00[0x24];
    BattleCommandSweepingHitAreaTaskDebug *debug_24;
} BattleCommandSweepingHitAreaTaskDebugOwner;

extern BattleCommandSweepingHitAreaTaskGrid battle_state;
extern BattleCommandSweepingHitAreaTaskDebugOwner *battle_debug_root;
extern u32 battle_debug_flags;
extern const f32 lbl_803487D8;

extern void battle_characters_clear_control_flag(void);
extern void battle_actor_effective_mode(BattleCommandSweepingHitAreaTaskObject *object, s16 *x, s16 *y);
extern void *arena_allocate_tracked(u32 size);
extern s32 battle_motion_matrix_push(void *controller, void *model, u16 kind, u8 state);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern void battle_spread_to_xz_direction(Vec3f *out, f32 value);
extern void battle_point_transform_optional(Vec3f *input, Vec3f *output, void *controller);
extern void battle_object_local_to_world(Vec3f *input, Vec3f *output, BattleCommandSweepingHitAreaTaskObject *object);
extern s32 battle_point_xz_within_67_5(Vec3f *point);
extern s8 battle_grid_collect_triangle(Vec3f *a, Vec3f *b, Vec3f *c, s8 *output);
extern s32 battle_actor_state_byte_equals(s8 target, BattleCommandSweepingHitAreaTaskObject *object);
extern void battle_character_enable_action_state(BattleCommandSweepingHitAreaTaskObject *object);
extern void battle_object_prepare_update(BattleCommandSweepingHitAreaTaskObject *object, s16 x, s16 y, s32 option);
extern s32 battle_characters_on_opposite_sides(s8 target, BattleCommandSweepingHitAreaTaskObject *object);
extern void battle_draw_coloured_line(const Vec3f *first, const Vec3f *second, const BattleCommandSweepingHitAreaTaskColor *color_a,
                        const BattleCommandSweepingHitAreaTaskColor *color_b);
extern void battle_character_finish_history_entry(BattleCommandSweepingHitAreaTaskActor *actor);
extern void battle_motion_matrix_remove_by_node(void *controller, void *model, u16 kind);
extern void arena_free_list0_clone(void *block);

void battle_command_sweeping_hit_area_task(BattleCommandSweepingHitAreaTaskTask *task) {
    s16 i;
    s8 found;
    Vec3f *third;
    s16 k;
    s8 id;
    BattleCommandSweepingHitAreaTaskPayload *payload;
    BattleCommandSweepingHitAreaTaskActor *actor;
    s16 count;
    s32 option;
    Vec3f transformed[2];
    Vec3f base;
    s8 targets[14];
    Vec3f reference;
    Vec3f output;
    BattleCommandSweepingHitAreaTaskColor color_a;
    BattleCommandSweepingHitAreaTaskColor color_b;

    option = 0;
    payload = task->payload_24;
    actor = payload->object_04->inner_24->actor_4C;
    if (payload->config_44->flags_10 & 0x400) {
        option = 1;
    }
    switch (task->state_19) {
    case 0:
        actor->flags_EC |= 0x80000;
        actor->flags_EC |= 0x40000;
        battle_characters_clear_control_flag();
        battle_actor_effective_mode(payload->object_04, &payload->x_1A, &payload->y_1C);
        task->state_19 = 1;
    case 1:
        if (payload->tick_00 < payload->config_44->start_14) {
            break;
        }
        task->state_19 = 2;
        switch (payload->config_44->flags_10 & 0xF) {
        case 2:
            payload->controller_08 = arena_allocate_tracked(0x40);
            battle_motion_matrix_push(payload->controller_08, actor->model_154, payload->config_44->kind_18, 0);
            break;
        }
        battle_vector_copy(&payload->config_44->origin_1C, &payload->ends_20[0]);
        battle_vector_copy(&payload->config_44->origin_1C, &payload->ends_20[1]);
        battle_spread_to_xz_direction(&payload->velocity_38, payload->config_44->scale_30);
        break;
    case 2:
        count = 3;
        for (i = 0; i < 2; i++) {
            if (payload->controller_08 != 0) {
                battle_point_transform_optional(&payload->ends_20[i], &transformed[i], payload->controller_08);
                battle_point_transform_optional(&payload->config_44->origin_1C, &base, payload->controller_08);
            } else {
                battle_object_local_to_world(&payload->ends_20[i], &transformed[i], payload->object_04);
                battle_object_local_to_world(&payload->config_44->origin_1C, &base, payload->object_04);
            }
            if (battle_point_xz_within_67_5(&transformed[i]) == 0) {
                count--;
            }
        }
        battle_vector_copy(&payload->ends_20[0], &reference);
        reference.x = lbl_803487D8;
        if (payload->controller_08 != 0) {
            battle_point_transform_optional(&reference, &output, payload->controller_08);
        } else {
            battle_object_local_to_world(&reference, &output, payload->object_04);
        }
        if (battle_point_xz_within_67_5(&output) == 0) {
            count--;
        }
        third = &transformed[1];
        found = battle_grid_collect_triangle(&base, &transformed[0], third, targets);
        for (k = 0; k < found; k++) {
            id = targets[k];
            if (id < 0) {
                break;
            }
            if (id == actor->id_00) {
                continue;
            }
            if (payload->seen_0C[id] != 0) {
                continue;
            }
            payload->seen_0C[id] = 1;
            actor->target_5A = targets[k];
            if (battle_actor_state_byte_equals(targets[k], payload->object_04) != 0) {
                if (!(payload->config_44->flags_2C & 0x4000)) {
                    task->state_19 = 0xFA;
                }
                if (payload->config_44->flags_2C & 0x400) {
                    battle_character_enable_action_state(payload->object_04);
                } else {
                    actor->flags_EC |= 0x80;
                    battle_object_prepare_update(payload->object_04, payload->x_1A, payload->y_1C, option);
                    actor->flags_EC &= ~0x80;
                }
            } else if (payload->config_44->flags_2C & 0x2000) {
                if (battle_characters_on_opposite_sides(targets[k], payload->object_04) != 0) {
                    if (payload->config_44->flags_2C & 0x400) {
                        battle_character_enable_action_state(payload->object_04);
                    } else {
                        actor->flags_EC |= 0x80;
                        battle_object_prepare_update(payload->object_04, payload->x_1A, payload->y_1C, option);
                        actor->flags_EC &= ~0x80;
                    }
                }
            }
            if (payload->config_44->flags_2C & 0x8000) {
                task->state_19 = 0xFA;
            }
        }
        if ((battle_debug_root != 0 && (battle_debug_root->debug_24->flags_3C & 0x40)) ||
            (battle_debug_flags & 0x20000000)) {
            color_a.red = 0xFF;
            color_a.green = 0xFF;
            color_a.blue = 0;
            color_a.alpha = 0;
            color_b.red = 0xFF;
            color_b.green = 0xFF;
            color_b.blue = 0;
            color_b.alpha = 0;
            battle_draw_coloured_line(&base, &transformed[0], &color_a, &color_b);
            battle_draw_coloured_line(&base, third, &color_a, &color_b);
            battle_draw_coloured_line(&transformed[0], third, &color_a, &color_b);
        }
        if (payload->tick_00 < payload->config_44->limit_16 || payload->config_44->limit_16 == 0) {
            payload->ends_20[0].x += payload->velocity_38.x * payload->config_44->speed_28;
            payload->ends_20[0].z += payload->velocity_38.z * payload->config_44->speed_28;
            payload->ends_20[1].x -= payload->velocity_38.x * payload->config_44->speed_28;
            payload->ends_20[1].z += payload->velocity_38.z * payload->config_44->speed_28;
        }
        if (count <= 0) {
            task->state_19 = 0xFA;
        }
        break;
    case 3:
        break;
    case 4:
        if (battle_state.flags_1CC & 0x20) {
            task->state_19 = 1;
            payload->tick_00 = payload->config_44->start_14;
        }
        break;
    case 0xFA:
        battle_character_finish_history_entry(actor);
        if (payload->controller_08 != 0) {
            battle_motion_matrix_remove_by_node(payload->controller_08, actor->model_154, payload->config_44->kind_18);
            arena_free_list0_clone(payload->controller_08);
        }
        task->flags_18 |= 0x40;
        battle_state.count_1C4--;
        return;
    }
    payload->tick_00++;
    if (payload->config_44->flags_06 & 0x2000) {
        if ((s32)task->state_19 != 1) {
            battle_state.flags_1CC |= 0x10;
        }
        if ((battle_state.flags_1CC & 0x80) && !(battle_state.flags_1CC & 0x20)) {
            switch (task->state_19) {
            case 1:
                task->state_19 = 4;
                break;
            }
        }
    }
}
