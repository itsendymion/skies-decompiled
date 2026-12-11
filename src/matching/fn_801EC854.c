typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldPuzzleProximitySoundsRecord {
    u8 pad_00[0x24];
    u32 near_24;
    u32 far_28;
} FieldPuzzleProximitySoundsRecord;

typedef struct FieldPuzzleProximitySoundsConfig {
    u8 pad_00[0x10];
    FieldPuzzleProximitySoundsRecord *record_10;
} FieldPuzzleProximitySoundsConfig;

typedef struct FieldPuzzleProximitySoundsState {
    u8 pad_000[0x1C8];
    FieldPuzzleProximitySoundsConfig *config_1C8;
    u8 pad_1CC[0x52];
    u8 sound_a_21E;
    u8 sound_b_21F;
    u8 pad_220[0x1C];
    void *sound_a_23C;
    void *sound_b_240;
} FieldPuzzleProximitySoundsState;

extern void sound_request_stop_by_id(void *handle);
extern void *sound_effect_play(s32 channel, s32 enabled, s32 cue);
extern void sound_handle_set_volume(void *handle, s32 volume);

void field_puzzle_proximity_sounds(FieldPuzzleProximitySoundsState *state, s32 distance)
{
    if ((f32)distance < (f32)state->config_1C8->record_10->near_24) {
        if (state->sound_a_21E != 0) {
            sound_request_stop_by_id(state->sound_a_23C);
            state->sound_a_21E = 0;
        }
        if (state->sound_b_21F == 0) {
            state->sound_b_240 = sound_effect_play(0, 1, 0x24);
            state->sound_b_21F = 1;
            sound_handle_set_volume(state->sound_b_240, 127);
        }
    } else {
        s16 volume;

        if (state->sound_b_21F != 0) {
            sound_request_stop_by_id(state->sound_b_240);
            state->sound_b_21F = 0;
        }
        if (state->sound_a_21E == 0) {
            state->sound_a_23C = sound_effect_play(0, 1, 0x23);
            state->sound_a_21E = 1;
        }
        volume = (s32)((100.0f - ((f32)distance - (f32)state->config_1C8->record_10->near_24) *
                                     (100.0f / ((f32)state->config_1C8->record_10->far_28 - (f32)state->config_1C8->record_10->near_24))) /
                       10.0f) *
                 10;
        sound_handle_set_volume(state->sound_a_23C, (s8)(s32)(1.27 * volume));
    }
}
