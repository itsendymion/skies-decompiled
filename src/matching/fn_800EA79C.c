typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleResultsSoundsStepRecent {
    s16 id_00;
    s16 age_02;
} BattleResultsSoundsStepRecent;

typedef struct BattleResultsSoundsStepRequest {
    u32 handle_00;
    s16 type_04;
    s16 delay_06;
    s16 flags_08;
    s16 repeat_0A;
} BattleResultsSoundsStepRequest;

typedef struct BattleResultsSoundsStepSound {
    u8 pad_00[0x14F4];
    s16 count_14F4;
    BattleResultsSoundsStepRecent recent_14F6[16];
    u8 pad_1536[2];
    BattleResultsSoundsStepRequest requests_1538[16];
} BattleResultsSoundsStepSound;

extern BattleResultsSoundsStepSound *battle_results_state;

extern u32 sound_effect_play(s32 priority, s8 index, s8 variant);
extern void sound_request_stop_by_id(u32 handle);

static inline u32 fn_800EA79C_play(s32 priority, int type)
{
    BattleResultsSoundsStepSound *sound;
    s16 k;

    sound = battle_results_state;
    for (k = 0; k < 16; k++) {
        if (sound->recent_14F6[k].id_00 == type) {
            return 0;
        }
    }
    sound->recent_14F6[sound->count_14F4].id_00 = type;
    battle_results_state->count_14F4++;
    return sound_effect_play(priority, 1, (s8)type);
}

void battle_results_sounds_step(void)
{
    s16 i;
    s16 played;
    s32 priority;
    BattleResultsSoundsStepRequest *request;

    battle_results_state->count_14F4 = 0;
    for (i = 0; i < 16; i++) {
        if (battle_results_state->recent_14F6[i].id_00 != -1) {
            if (battle_results_state->recent_14F6[i].age_02 >= 2) {
                battle_results_state->recent_14F6[i].id_00 = -1;
                battle_results_state->recent_14F6[i].age_02 = 0;
            } else {
                battle_results_state->recent_14F6[i].age_02++;
            }
        }
    }
    for (i = 0; i < 16; i++) {
        request = &battle_results_state->requests_1538[i];
        played = 0;
        if (request->type_04 >= 0) {
            if (request->delay_06 <= 0) {
                switch (request->type_04) {
                case 25:
                    priority = 1;
                    break;
                case 4:
                case 6:
                case 8:
                case 10:
                case 12:
                case 14:
                case 16:
                case 18:
                case 20:
                case 22:
                case 24:
                default:
                    priority = 8;
                    break;
                }
                if (request->flags_08 & 1) {
                    request->handle_00 = fn_800EA79C_play(priority, request->type_04);
                    played = 1;
                    request->flags_08 &= ~1;
                    request->type_04 = -1;
                }
                if (request->flags_08 & 2) {
                    request->handle_00 = fn_800EA79C_play(priority, request->type_04);
                    played = 1;
                    request->flags_08 &= ~2;
                }
                if (request->flags_08 & 4) {
                    request->handle_00 = fn_800EA79C_play(priority, request->type_04);
                    request->delay_06 = request->repeat_0A;
                }
                if (request->handle_00 == 0) {
                    request->type_04 = -1;
                    request->flags_08 = 0;
                    request->delay_06 = 0;
                    request->repeat_0A = 0;
                }
            } else {
                request->delay_06--;
            }
        }
        if (played == 0 && request->flags_08 == 8) {
            sound_request_stop_by_id(battle_results_state->requests_1538[i].handle_00);
            request->flags_08 &= ~0xB;
            request->type_04 = -1;
        }
    }
}
