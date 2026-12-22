typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleCommandSeRequestTaskState {
    u8 pad_00[0xEC];
    u32 flags_EC;
    u32 flags_F0;
} BattleCommandSeRequestTaskState;

typedef struct BattleCommandSeRequestTaskModel {
    u8 pad_00[0xC];
    u8 name_0C[1];
} BattleCommandSeRequestTaskModel;

typedef struct BattleCommandSeRequestTaskActor {
    u8 pad_00[0x10];
    BattleCommandSeRequestTaskModel *model_10;
    u8 pad_14[0x38];
    BattleCommandSeRequestTaskState *state_4C;
} BattleCommandSeRequestTaskActor;

typedef struct BattleCommandSeRequestTaskOwner {
    u8 pad_00[0x24];
    BattleCommandSeRequestTaskActor *actor_24;
} BattleCommandSeRequestTaskOwner;

typedef struct BattleCommandSeRequestTaskSource {
    u8 pad_00[0x10];
    u32 flags_10;
    u8 pad_14[4];
    s16 kind_18;
    s16 start_1A;
    s16 end_1C;
    s16 index_1E;
    s16 sound_20;
    s16 priority_22;
    s16 sound_24;
    s16 sound_26;
} BattleCommandSeRequestTaskSource;

typedef struct BattleCommandSeRequestTaskPayload {
    u16 frame_00;
    u8 pad_02[2];
    s32 handle_04;
    BattleCommandSeRequestTaskOwner *owner_08;
    BattleCommandSeRequestTaskSource *source_0C;
} BattleCommandSeRequestTaskPayload;

typedef struct BattleCommandSeRequestTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    BattleCommandSeRequestTaskPayload *payload_24;
} BattleCommandSeRequestTaskTask;

typedef struct BattleCommandSeRequestTaskGlobals {
    u8 pad_00[0x6C];
    u32 flags_6C;
    s16 index_70;
    u8 pad_72[0x152];
    s32 pending_1C4;
} BattleCommandSeRequestTaskGlobals;

extern BattleCommandSeRequestTaskGlobals battle_state;

extern s32 battle_action_sound_id_at(s32 sound);
extern s32 game_rand(void);
extern s32 sound_effect_play(s32 priority, s8 index, s8 variant);
extern void *battle_character_resolve_partner(BattleCommandSeRequestTaskOwner *owner);
extern s32 battle_character_motion_matches_action(void *object, s16 kind, s16 value);
extern void sound_request_stop_by_id(s32 handle);
extern void sound_handle_set_volume(s32 handle, s32 value);
extern s32 sound_handle_is_playing(s32 handle);
extern s8 battle_name_classify_six_pairs(u8 *name);
extern void battle_command_task_abort_check(BattleCommandSeRequestTaskSource *source, u8 *state);

void battle_command_se_request_task(BattleCommandSeRequestTaskTask *task)
{
    BattleCommandSeRequestTaskPayload *payload;
    BattleCommandSeRequestTaskState *state;
    BattleCommandSeRequestTaskSource *source;
    s16 choices[3];
    s16 count;
    s16 pick;
    s32 variant;
    void *object;
    BattleCommandSeRequestTaskOwner *owner;

    count = 0;
    payload = task->payload_24;
    owner = payload->owner_08;
    state = owner->actor_24->state_4C;
    switch (task->state_19) {
    case 0:
        if (payload->source_0C->kind_18 == 1) {
            task->state_19 = 0xFA;
            return;
        }
        task->state_19 = 1;
        if (payload->source_0C->index_1E == 0) {
            payload->source_0C->index_1E = battle_state.index_70;
        }
        /* fall through */
    case 1:
        if (payload->frame_00 != payload->source_0C->start_1A) {
            break;
        }
        variant = battle_action_sound_id_at(payload->source_0C->sound_20);
        source = payload->source_0C;
        switch (source->kind_18) {
        case 6:
            if (source->sound_20 != 0) {
                choices[count] = battle_action_sound_id_at(source->sound_20);
                count++;
            }
            if (payload->source_0C->sound_24 != 0) {
                choices[count] = battle_action_sound_id_at(payload->source_0C->sound_24);
                count++;
            }
            if (payload->source_0C->sound_26 != 0) {
                choices[count] = battle_action_sound_id_at(payload->source_0C->sound_26);
                count++;
            }
            if (count != 0) {
                pick = game_rand() % count;
            } else {
                pick = 0;
            }
            source = payload->source_0C;
            payload->handle_04 = sound_effect_play(source->priority_22, (s8)source->index_1E, (s8)choices[pick]);
            break;
        case 4:
        case 5:
            break;
        default:
            payload->handle_04 = sound_effect_play(source->priority_22, (s8)source->index_1E, (s8)variant);
            break;
        }
        task->state_19 = 2;
        break;
    case 2:
        source = payload->source_0C;
        switch (source->kind_18) {
        default:
            task->state_19 = 0xFA;
            break;
        case 2:
            if (state->flags_EC & 0x20000) {
                sound_request_stop_by_id(payload->handle_04);
                task->state_19 = 0xFA;
            }
            break;
        case 3:
            if (state->flags_F0 & 0x200000) {
                state->flags_F0 &= ~0x200000U;
                sound_request_stop_by_id(payload->handle_04);
                task->state_19 = 0xFA;
            }
            break;
        case 5:
            if (state->flags_F0 & 0x100000) {
                variant = battle_action_sound_id_at(source->sound_20);
                state->flags_F0 &= ~0x100000U;
                source = payload->source_0C;
                payload->handle_04 = sound_effect_play(source->priority_22, (s8)source->index_1E, (s8)variant);
                task->state_19 = 0xFA;
            }
            break;
        case 4:
            object = battle_character_resolve_partner(owner);
            if (battle_character_motion_matches_action(object, 0xB, -1) != 0 || battle_character_motion_matches_action(object, 0x20, -1) != 0) {
                variant = battle_action_sound_id_at(payload->source_0C->sound_20);
                source = payload->source_0C;
                payload->handle_04 = sound_effect_play(source->priority_22, (s8)source->index_1E, (s8)variant);
                task->state_19 = 0xFA;
            }
            if (payload->frame_00 >= payload->source_0C->end_1C) {
                task->state_19 = 0xFA;
            }
            break;
        }
        if (payload->handle_04 != 0 && (state->flags_EC & 0x100000)) {
            sound_handle_set_volume(payload->handle_04, -0x20);
        }
        if (task->state_19 == 0xFA && payload->handle_04 != 0 && (payload->source_0C->flags_10 & 0x8000)) {
            battle_state.flags_6C |= 0x200;
            task->state_19 = 3;
        }
        break;
    case 3:
        if (sound_handle_is_playing(payload->handle_04) == 0) {
            task->state_19 = 0xFA;
        } else {
            battle_state.flags_6C |= 0x200;
            break;
        }
        /* fall through */
    case 0xF9:
        if (payload->handle_04 != 0) {
            sound_request_stop_by_id(payload->handle_04);
        }
        /* fall through */
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    }
    payload->frame_00++;
    if ((state->flags_EC & 0x100) && battle_name_classify_six_pairs(payload->owner_08->actor_24->model_10->name_0C) < 0) {
        task->state_19 = 0xFA;
    }
    battle_command_task_abort_check(payload->source_0C, &task->state_19);
}
