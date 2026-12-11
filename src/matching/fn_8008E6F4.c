typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct BattlePieceKnockOffTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattlePieceKnockOffTaskVec3;

typedef struct BattlePieceKnockOffTaskActor {
    s8 id_00;
    u8 pad_01[0x153];
    void *model_154;
} BattlePieceKnockOffTaskActor;

typedef struct BattlePieceKnockOffTaskInner {
    u8 pad_00[0x14];
    s16 count_14;
    u8 pad_16[6];
    BattlePieceKnockOffTaskVec3 position_1C;
    u8 pad_28[0x24];
    BattlePieceKnockOffTaskActor *actor_4C;
} BattlePieceKnockOffTaskInner;

typedef struct BattlePieceKnockOffTaskOwner {
    u8 pad_00[0x24];
    BattlePieceKnockOffTaskInner *inner_24;
} BattlePieceKnockOffTaskOwner;

typedef struct BattlePieceKnockOffTaskResource {
    u8 pad_00[0x10];
    s16 kind_10;
    s16 delay_12;
    BattlePieceKnockOffTaskVec3 scale_14;
} BattlePieceKnockOffTaskResource;

typedef struct BattlePieceKnockOffTaskPiece {
    void *handle_00;
    u8 pad_04[4];
    void *model_08;
    u8 pad_0C[0x10];
    BattlePieceKnockOffTaskVec3 position_1C;
    s32 rotation_28[3];
} BattlePieceKnockOffTaskPiece;

typedef struct BattlePieceKnockOffTaskRender {
    u32 flags_00;
    u32 pad_04;
    u32 flags_08;
    f32 alpha_0C;
} BattlePieceKnockOffTaskRender;

typedef struct BattlePieceKnockOffTaskWork {
    BattlePieceKnockOffTaskOwner *owner_00;
    BattlePieceKnockOffTaskResource *resource_04;
    BattlePieceKnockOffTaskPiece piece_08;
    u8 pad_3C[0x18];
    u8 motion_54[0x40];
    u8 effect_94[0x30];
    s32 enabled_C4;
    u32 color_C8;
    f32 fade_CC;
    BattlePieceKnockOffTaskRender render_D0;
    u8 pad_E0[0x18];
    BattlePieceKnockOffTaskVec3 velocity_F8;
    BattlePieceKnockOffTaskVec3 direction_104;
    s16 timer_110;
    s16 bounces_112;
} BattlePieceKnockOffTaskWork;

typedef struct BattlePieceKnockOffTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattlePieceKnockOffTaskWork *work_24;
} BattlePieceKnockOffTaskTask;

extern s16 *battle_keyed_list_values[];

extern void battle_mld_add_reference(s32 value);
extern s32 battle_keyed_node_insert(s32 id, s32 kind);
extern void battle_motion_matrix_push(void *motion, void *model, u16 kind, s32 flag);
extern void battle_point_transform_optional(BattlePieceKnockOffTaskVec3 *origin, BattlePieceKnockOffTaskVec3 *position, void *motion);
extern void vector_normalise(BattlePieceKnockOffTaskVec3 *vector);
extern void battle_vector_copy(BattlePieceKnockOffTaskVec3 *source, BattlePieceKnockOffTaskVec3 *destination);
extern s32 game_rand(void);
extern void draw_context_init_default(BattlePieceKnockOffTaskRender *render);
extern void battle_keyed_node_set_value(s32 id, s32 kind, s32 flag);
extern void battle_object_submit_glow(void *effect);
extern void battle_mld_file_id_release(s32 value);
extern void battle_motion_matrix_remove_by_node(void *motion, void *model, u16 kind);
extern void battle_keyed_node_remove(s32 id, s32 kind);
extern void draw_context_push(BattlePieceKnockOffTaskRender *render);
extern BattlePieceKnockOffTaskOwner *battle_character_find_by_id_or_first(s32 id);
extern void *ninja_tree_nth_node_preorder(void *model, u16 kind);
extern void ninja_tree_show_or_hide_forward(void *handle, s32 flag);
extern void battle_object_bind_texture_list(void *model);
extern void battle_model_reference_draw(BattlePieceKnockOffTaskPiece *piece);
extern void draw_context_pop(BattlePieceKnockOffTaskRender *render);
extern void fog_turn_off(void);

static inline void show_piece(BattlePieceKnockOffTaskWork *work, BattlePieceKnockOffTaskActor *actor, BattlePieceKnockOffTaskPiece *piece)
{
    BattlePieceKnockOffTaskOwner *owner;
    BattlePieceKnockOffTaskInner *other;
    s16 kind;
    s32 id;
    s32 i;

    kind = work->resource_04->kind_10;
    id = actor->id_00;
    owner = battle_character_find_by_id_or_first(id);
    other = owner->inner_24;
    ninja_tree_show_or_hide_forward(ninja_tree_nth_node_preorder(owner->inner_24->actor_4C->model_154, kind), 1);
    for (i = 0; i < other->count_14; i++) {
        if (battle_keyed_list_values[id][i] == 0) {
            break;
        }
        if (battle_keyed_list_values[id][i] > kind) {
            ninja_tree_show_or_hide_forward(ninja_tree_nth_node_preorder(battle_character_find_by_id_or_first(id)->inner_24->actor_4C->model_154, battle_keyed_list_values[id][i]), 0);
        }
    }
    battle_object_bind_texture_list(piece->model_08);
    battle_model_reference_draw(piece);
    ninja_tree_show_or_hide_forward(piece->handle_00, 0);
}

void battle_piece_knock_off_task(BattlePieceKnockOffTaskTask *task)
{
    BattlePieceKnockOffTaskWork *work;
    BattlePieceKnockOffTaskResource *resource;
    BattlePieceKnockOffTaskInner *inner;
    BattlePieceKnockOffTaskActor *actor;
    BattlePieceKnockOffTaskPiece *piece;
    s32 active;
    BattlePieceKnockOffTaskVec3 delta;
    BattlePieceKnockOffTaskVec3 origin;
    active = 0;
    work = task->work_24;
    piece = &work->piece_08;
    resource = work->resource_04;
    inner = work->owner_00->inner_24;
    actor = work->owner_00->inner_24->actor_4C;
    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(1);
        if (battle_keyed_node_insert(actor->id_00, work->resource_04->kind_10) == 0) {
            task->state_19 = 5;
        }
        if (resource->delay_12 != 0) {
            task->state_19 = 1;
        } else {
            task->state_19 = 2;
        }
        work->timer_110 = 0;
        break;
    case 1:
        if (work->timer_110 >= resource->delay_12) {
            task->state_19 = 2;
            work->timer_110 = 0;
            battle_motion_matrix_push(work->motion_54, actor->model_154, resource->kind_10, 0);
        } else {
            work->timer_110++;
        }
        break;
    case 2:
        if (piece->handle_00 != 0) {
            origin.z = origin.y = origin.x = 0.0f;
            battle_point_transform_optional(&origin, &piece->position_1C, work->motion_54);
            origin.x = inner->position_1C.x;
            origin.y = inner->position_1C.y;
            origin.z = inner->position_1C.z;
            delta.x = piece->position_1C.x - origin.x;
            delta.y = piece->position_1C.y - origin.y;
            delta.z = piece->position_1C.z - origin.z;
            vector_normalise(&delta);
            work->velocity_F8.x = delta.x * work->resource_04->scale_14.x;
            work->velocity_F8.y = delta.y * work->resource_04->scale_14.y;
            work->velocity_F8.z = delta.z * work->resource_04->scale_14.z;
            battle_vector_copy(&work->velocity_F8, &work->direction_104);
            piece->rotation_28[0] = (s32)((65536.0f / 360.0f) * (360.0f * ((1.0f / 32768.0f) * (f32)game_rand())));
            piece->rotation_28[1] = (s32)((65536.0f / 360.0f) * (360.0f * ((1.0f / 32768.0f) * (f32)game_rand())));
            piece->rotation_28[2] = (s32)((65536.0f / 360.0f) * (360.0f * ((1.0f / 32768.0f) * (f32)game_rand())));
            work->bounces_112 = 0;
            draw_context_init_default(&work->render_D0);
            work->render_D0.flags_00 |= 0x800;
            work->render_D0.flags_08 |= 0x1800;
            battle_keyed_node_set_value(actor->id_00, work->resource_04->kind_10, 1);
            task->state_19 = 3;
        } else {
            task->state_19 = 5;
        }
        /* fall through */
    case 3:
        active = 1;
        piece->rotation_28[0] += 0x71C;
        piece->rotation_28[1] += 0x71C;
        piece->rotation_28[2] += 0x71C;
        piece->position_1C.x += work->velocity_F8.x;
        piece->position_1C.y += work->velocity_F8.y;
        piece->position_1C.z += work->velocity_F8.z;
        work->velocity_F8.y -= 0.5f;
        if (piece->position_1C.y <= 0.0f) {
            piece->position_1C.y = 0.0f;
            work->bounces_112++;
            work->velocity_F8.x = 0.8f * work->direction_104.x;
            work->velocity_F8.y = 0.8f * work->direction_104.y;
            work->velocity_F8.z = 0.8f * work->direction_104.z;
            battle_vector_copy(&work->velocity_F8, &work->direction_104);
        }
        if (work->bounces_112 >= 2) {
            work->render_D0.alpha_0C = -(0.1f * (f32)work->timer_110);
            if (work->render_D0.alpha_0C <= -1.0f) {
                work->render_D0.alpha_0C = -1.0f;
                work->timer_110 = 0;
                task->state_19 = 5;
            }
            work->enabled_C4 = 1;
            work->color_C8 = 0xFF0000FF;
            work->fade_CC = 0.1f * (f32)work->timer_110;
            battle_object_submit_glow(work->effect_94);
            work->timer_110++;
        }
        break;
    case 5:
        battle_mld_file_id_release(1);
        battle_motion_matrix_remove_by_node(work->motion_54, actor->model_154, resource->kind_10);
        battle_keyed_node_remove(actor->id_00, work->resource_04->kind_10);
        task->state_19 = 6;
        break;
    case 6:
        task->flags_18 |= 0x40;
        break;
    }
    if (active == 1) {
        draw_context_push(&work->render_D0);
        if (piece->handle_00 != 0) {
            show_piece(work, actor, piece);
        }
        draw_context_pop(&work->render_D0);
        fog_turn_off();
    }
}
