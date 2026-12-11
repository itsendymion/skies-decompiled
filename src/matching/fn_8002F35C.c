typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleMusicStepQueueAdvanceEntry {
    u32 flags_00;
    u32 pad_04;
    u32 first_08;
    u32 second_0C;
    u8 pad_10[0x14];
} BattleMusicStepQueueAdvanceEntry;

typedef struct BattleMusicStepQueueAdvanceStep {
    u16 id_00;
    s16 delay_02;
} BattleMusicStepQueueAdvanceStep;

typedef struct BattleMusicStepQueueAdvanceTrack {
    s16 position_00;
    u8 pad_02[2];
    BattleMusicStepQueueAdvanceStep *steps_04;
} BattleMusicStepQueueAdvanceTrack;

typedef struct BattleMusicStepQueueAdvanceQueue {
    u8 pad_00[4];
    s16 countdown_04;
    u8 pad_06[6];
    BattleMusicStepQueueAdvanceTrack tracks_0C[1];
} BattleMusicStepQueueAdvanceQueue;

extern BattleMusicStepQueueAdvanceEntry lbl_8030A6D4[];
extern BattleMusicStepQueueAdvanceQueue battle_music_step_queue;
extern s32 active_pad_index;
extern s32 battle_mode_state;
extern s32 current_battle_phase;
extern s32 battle_turn_slot;

void battle_music_step_queue_advance(void)
{
    BattleMusicStepQueueAdvanceTrack *track;
    BattleMusicStepQueueAdvanceStep *step;
    s16 countdown;
    u16 id;

    if (lbl_8030A6D4[active_pad_index].flags_00 & 0x1000) {
        battle_mode_state = 8;
    }
    lbl_8030A6D4[active_pad_index].flags_00 = 0;
    lbl_8030A6D4[active_pad_index].first_08 = 0;
    lbl_8030A6D4[active_pad_index].second_0C = 0;
    if (current_battle_phase != 1) {
        return;
    }
    countdown = battle_music_step_queue.countdown_04;
    battle_music_step_queue.countdown_04 = countdown - 1;
    if (countdown > 0) {
        return;
    }
    track = &battle_music_step_queue.tracks_0C[battle_turn_slot];
    step = &track->steps_04[track->position_00++];
    id = step->id_00;
    if (id == 0xFFFF) {
        track->position_00 = 0;
        step = &track->steps_04[track->position_00++];
        id = step->id_00;
    }
    battle_music_step_queue.countdown_04 = step->delay_02;
    lbl_8030A6D4[active_pad_index].flags_00 = id;
    lbl_8030A6D4[active_pad_index].first_08 = id;
    lbl_8030A6D4[active_pad_index].second_0C = id;
}
