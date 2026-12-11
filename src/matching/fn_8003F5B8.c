typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleActorRequestVoiceForModeState {
    char pad_00_50[0x50];
    u32 flags_50;
    char pad_54[0x9C];
    u32 flags_F0;
} BattleActorRequestVoiceForModeState;

typedef struct BattleActorRequestVoiceForModeInner {
    char pad_00[0x4C];
    BattleActorRequestVoiceForModeState *state_4C;
} BattleActorRequestVoiceForModeInner;

typedef struct BattleActorRequestVoiceForModeObject {
    char pad_00[0x24];
    BattleActorRequestVoiceForModeInner *inner_24;
} BattleActorRequestVoiceForModeObject;

typedef struct BattleActorRequestVoiceForModeGlobal {
    char pad_00[0x72];
    s8 value_72;
    char pad_73[9];
    u32 value_7C;
} BattleActorRequestVoiceForModeGlobal;

extern BattleActorRequestVoiceForModeGlobal battle_state;

extern s8 battle_voice_open_stream(s16 first, s16 second, s8 variant,
                      BattleActorRequestVoiceForModeObject *object);
extern void battle_stv_load_task_create_for_crew(void);
extern int battle_route_key_classify(s16 selector, s16 value);

s8 battle_actor_request_voice_for_mode(BattleActorRequestVoiceForModeObject *object, s16 mode, s16 value,
                s16 first, s16 second) {
    BattleActorRequestVoiceForModeState *state = object->inner_24->state_4C;
    u32 flags = state->flags_F0;
    s8 first_result;
    s8 result;

    if ((flags & 0x20) == 0) {
        return 0;
    }

    if (flags & 0x8000) {
        state->flags_F0 &= ~0x20U;
        return 0;
    }

    switch (mode) {
    case 0x15:
    case 0x16:
        {
            s8 primary = battle_voice_open_stream(mode, second, 6, object);
            result = (state->flags_50 & 0x00800000) ? 0 :
                battle_voice_open_stream(first, second, 0, object);
            if (result < 0 || primary < 0) {
                result = -1;
            } else {
                result = result + primary;
            }
        }
        break;
    case 0x10:
    case 0x17:
        result = battle_voice_open_stream(first, second, 0, object);
        first_result = battle_voice_open_stream(0x10, second, 7, object);
        if (result < 0 || first_result < 0) {
            result = -1;
        } else {
            result = result + first_result;
        }
        break;
    case 0x11:
        result = battle_voice_open_stream(mode, -1, 8, object);
        break;
    case 0x18:
        if (value == 0x3C) {
            battle_stv_load_task_create_for_crew();
            battle_state.value_72 = *(s8 *)state;
            battle_state.value_7C = 0;
            result = 1;
        } else {
            result = battle_voice_open_stream(mode, value, 1, object);
        }
        break;
    case 0x1D:
        switch (battle_route_key_classify(0x1D, value)) {
        case 0:
            result = battle_voice_open_stream(mode, value, 2, object);
            break;
        case 1:
            result = battle_voice_open_stream(first, second, 0, object);
            break;
        case 2:
            battle_voice_open_stream(mode, value, 2, object);
            result = battle_voice_open_stream(first, second, 0, object);
            break;
        }
        break;
    case 0x0E:
        result = battle_voice_open_stream(mode, value, 3, object);
        break;
    case 0x1A:
    case 0x1B:
    case 0x1C:
        result = battle_voice_open_stream(mode, value, 4, object);
        break;
    case 0x1E:
        result = battle_voice_open_stream(mode, value, 5, object);
        break;
    case 0x14:
        result = battle_voice_open_stream(mode, value, 9, object);
        break;
    case 0x0F:
    case 0x12:
    case 0x13:
    case 0x19:
    default:
        result = 0;
        break;
    }

    if (result >= 0) {
        state->flags_F0 &= ~0x20U;
    }
    return result;
}
