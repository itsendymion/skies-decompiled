typedef signed char s8;

typedef struct BattleVoiceIsReadyInner {
    s8 entry_state;
    char inner_01[0x05];
    signed short state_06;
} BattleVoiceIsReadyInner;

typedef struct BattleVoiceIsReadyPayload {
    char payload_00[0x4C];
    BattleVoiceIsReadyInner *inner;
} BattleVoiceIsReadyPayload;

typedef struct BattleVoiceIsReadyObject {
    char object_00[0x24];
    BattleVoiceIsReadyPayload *payload;
} BattleVoiceIsReadyObject;

typedef struct BattleVoiceIsReadySlot {
    void *resource;
    s8 state;
    char reserved_05[0x0B];
} BattleVoiceIsReadySlot;

typedef struct BattleVoiceIsReadyGlobal {
    char global_00[0x72];
    s8 state;
    char global_73[0x09];
    void *resource_7C;
    void *resource_80;
    char global_84[0x48];
    BattleVoiceIsReadySlot slots[2];
} BattleVoiceIsReadyGlobal;

extern BattleVoiceIsReadyGlobal battle_state;
extern int audio_stream_always_ready(void *resource);

int battle_voice_is_ready(BattleVoiceIsReadyObject *object) {
    BattleVoiceIsReadyInner *inner = object->payload->inner;
    BattleVoiceIsReadyGlobal *global = &battle_state;
    s8 index;
    s8 matches = 0;

    if (global->state == inner->entry_state) {
        if (global->resource_7C != 0 && global->resource_80 != 0) {
            global->state = -1;
            return 1;
        }
        return 0;
    }

    for (index = 0; index < 2; index++) {
        if (inner->entry_state == global->slots[index].state &&
            global->slots[index].resource != 0) {
            if (audio_stream_always_ready(global->slots[index].resource) == 0) {
                return 0;
            }
            matches++;
        }
    }

    if (matches != 0) {
        return 1;
    }
    return -1;
}
