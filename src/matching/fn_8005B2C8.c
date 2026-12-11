typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandCopyTextureTaskVec3 {
    f32 x;
    f32 y;
    f32 z;
} BattleCommandCopyTextureTaskVec3;

typedef struct BattleCommandCopyTextureTaskTable {
    BattleCommandCopyTextureTaskVec3 *entries_00;
    u32 count_04;
} BattleCommandCopyTextureTaskTable;

typedef struct BattleCommandCopyTextureTaskState {
    s8 kind_00;
    u8 pad_01[5];
    s16 variant_06;
    u8 pad_08[0x60];
    f32 speed_68;
    u8 pad_6C[0x80];
    u32 flags_EC;
    u32 flags_F0;
    u8 pad_F4[0x64];
    u8 *resource_158;
    u8 pad_15C[4];
    f32 blend_160;
    u8 pad_164[0x90];
    BattleCommandCopyTextureTaskTable *table_1F4;
} BattleCommandCopyTextureTaskState;

typedef struct BattleCommandCopyTextureTaskModel {
    u8 pad_00[0x2C];
    u8 *records_2C;
} BattleCommandCopyTextureTaskModel;

typedef struct BattleCommandCopyTextureTaskActor {
    u8 pad_00[8];
    BattleCommandCopyTextureTaskTable *table_08;
    u8 pad_0C[4];
    BattleCommandCopyTextureTaskModel *model_10;
    s16 count_14;
    u8 pad_16[0x36];
    BattleCommandCopyTextureTaskState *state_4C;
} BattleCommandCopyTextureTaskActor;

typedef struct BattleCommandCopyTextureTaskOwner {
    u8 pad_00[0x24];
    BattleCommandCopyTextureTaskActor *actor_24;
} BattleCommandCopyTextureTaskOwner;

typedef struct BattleCommandCopyTextureTaskSource {
    u8 pad_00[8];
    s32 resource_08;
    u8 pad_0C[4];
    u32 flags_10;
    s16 start_14;
    u8 pad_16[6];
    u8 level_1C;
    u8 pad_1D[0xF];
    u32 selection_2C[8];
    u8 pad_4C[2];
    s16 length_4E;
} BattleCommandCopyTextureTaskSource;

typedef struct BattleCommandCopyTextureTaskPayload {
    s16 frame_00;
    u8 pad_02[2];
    BattleCommandCopyTextureTaskOwner *owner_04;
    f32 value_08;
    f32 rate_0C;
    u8 pad_10[0xC];
    BattleCommandCopyTextureTaskVec3 **vector_1C;
    u8 pad_20[0x40];
    BattleCommandCopyTextureTaskSource *source_60;
} BattleCommandCopyTextureTaskPayload;

typedef struct BattleCommandCopyTextureTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleCommandCopyTextureTaskPayload *payload_24;
} BattleCommandCopyTextureTaskTask;

typedef struct BattleCommandCopyTextureTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandCopyTextureTaskGlobals;

extern BattleCommandCopyTextureTaskGlobals battle_state;
extern s32 current_battle_phase;
extern const f32 lbl_80348820;
extern const f32 lbl_8034883C;
extern const f32 lbl_80348860;

extern s32 battle_name_classify_six_pairs(const char *name);
extern s32 battle_mld_add_reference(s32 resource);
extern s32 arena_allocate_filled(void *out, s32 size, u8 value);
extern void *memcpy(void *dst, const void *src, u32 size);
extern void fade_value_select_start(f32 *dst, s16 value);
extern void ninja_records_apply_selection_bitset(u8 *src, u8 *dst, s16 count, u32 *selection, s16 requested);
extern s32 fade_value_step_toward_zero(f32 *value, s16 steps);
extern s32 battle_mld_file_id_is_special(s32 resource);
extern void battle_mld_file_id_release(s32 resource);
extern u32 battle_slot_status_bits(s8 kind, u32 mask);
extern void battle_actor_release_vertex_table(BattleCommandCopyTextureTaskOwner *owner);

void battle_command_copy_texture_task(BattleCommandCopyTextureTaskTask *task)
{
    BattleCommandCopyTextureTaskActor *actor;
    BattleCommandCopyTextureTaskPayload *payload;
    BattleCommandCopyTextureTaskState *state;
    s16 i;

    payload = task->payload_24;
    actor = payload->owner_04->actor_24;
    state = actor->state_4C;
    if ((state->flags_EC & 0x100) != 0 && (s8)battle_name_classify_six_pairs((const char *)actor->model_10 + 0xC) < 0) {
        task->state_19 = 4;
    }
    switch (task->state_19) {
    case 0:
        battle_mld_add_reference(payload->source_60->resource_08);
        task->state_19 = 1;
    case 1:
        if (payload->frame_00 < payload->source_60->start_14) {
            break;
        }
        if (state->table_1F4 == 0) {
            arena_allocate_filled(&state->table_1F4, 8, 0);
            *state->table_1F4 = *actor->table_08;
            arena_allocate_filled(state->table_1F4, actor->table_08->count_04 * 0xC, 0);
            memcpy(state->table_1F4->entries_00, actor->table_08->entries_00, actor->table_08->count_04 * 0xC);
            for (i = 0; i < actor->table_08->count_04; i++) {
                state->table_1F4->entries_00[i] = **payload->vector_1C;
            }
        }
        payload->value_08 = lbl_8034883C + (f32)payload->source_60->level_1C / lbl_80348860;
        fade_value_select_start(&payload->value_08, payload->source_60->length_4E);
        task->state_19 = 2;
        if ((payload->source_60->flags_10 & 0x80000000) != 0) {
            payload->rate_0C = state->speed_68;
        }
        ninja_records_apply_selection_bitset(actor->model_10->records_2C, state->resource_158, actor->count_14, payload->source_60->selection_2C, 0x100);
    case 2:
        if (payload->frame_00 < payload->source_60->start_14 + payload->source_60->length_4E) {
            /* The duration is also the live r4 argument in retail. */
            fade_value_step_toward_zero(&payload->value_08, payload->source_60->length_4E);
        }
        state->blend_160 = payload->value_08;
        state->flags_F0 |= 0x1000;
        if (lbl_80348820 == payload->value_08) {
            state->flags_F0 &= ~0x1000U;
            state->flags_EC |= 0x400;
            state->flags_F0 |= 0x800;
        }
        if (payload->value_08 >= lbl_80348820) {
            task->state_19 = 3;
        }
        if (battle_mld_file_id_is_special(payload->source_60->resource_08) != 0 && payload->value_08 >= lbl_80348820) {
            battle_mld_file_id_release(payload->source_60->resource_08);
        }
        break;
    case 3:
        if ((s32)battle_slot_status_bits(state->kind_00, 0x4000) == 0) {
            if (current_battle_phase != 4) {
                task->state_19 = 4;
            } else {
                switch (state->variant_06) {
                case 0xE:
                    task->state_19 = 4;
                    break;
                }
            }
        }
        switch (current_battle_phase) {
        case 7:
            task->state_19 = 4;
            break;
        }
        break;
    case 4:
        battle_actor_release_vertex_table(payload->owner_04);
        task->state_19 = 0xFA;
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    }
    payload->frame_00++;
}
