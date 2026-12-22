typedef signed char s8;
typedef signed short s16;

typedef struct BattleVoiceOpenStreamData {
    s8 selector_00;
    s8 variant_01;
    s16 first_02;
    s16 second_04;
} BattleVoiceOpenStreamData;

typedef struct BattleVoiceOpenStreamInner {
    char pad_00[0x4C];
    BattleVoiceOpenStreamData *data_4C;
} BattleVoiceOpenStreamInner;

typedef struct BattleVoiceOpenStreamObject {
    char pad_00[0x24];
    BattleVoiceOpenStreamInner *inner_24;
} BattleVoiceOpenStreamObject;

typedef struct BattleVoiceOpenStreamSlot {
    void *resource_00;
    s8 selector_04;
    s8 variant_05;
    s16 first_06;
    s16 second_08;
    char pad_0A[6];
} BattleVoiceOpenStreamSlot;

typedef struct BattleVoiceOpenStreamGlobal {
    char pad_00[0xCC];
    BattleVoiceOpenStreamSlot slots[2];
} BattleVoiceOpenStreamGlobal;

extern BattleVoiceOpenStreamGlobal battle_state;
__declspec(section ".sdata2") extern const char battle_voice_path_start[];

extern int battle_sound_format_file_name(char *name, s16 first, s16 second,
                       BattleVoiceOpenStreamObject *object, s8 variant);
extern void fn_8025F120(char *dst, const char *src);
extern void fn_8025F0B0(char *dst, const char *src);
extern void *audio_stream_request_mode1_large(int type, int rate, int channels, int arg3,
                         int arg4, int arg5, const char *path);

int battle_voice_open_stream(s16 first, s16 second, s8 variant,
                BattleVoiceOpenStreamObject *object) {
    BattleVoiceOpenStreamData *data = object->inner_24->data_4C;
    s8 index;

    for (index = 0; index < 2; index++) {
        if (battle_state.slots[index].selector_04 == data->selector_00 &&
            battle_state.slots[index].first_06 == first &&
            battle_state.slots[index].second_08 == second &&
            battle_state.slots[index].variant_05 == variant) {
            return 1;
        }
    }

    {
        s8 empty_index = -1;

        for (index = 0; index < 2; index++) {
            if (battle_state.slots[index].resource_00 == 0) {
                empty_index = index;
                break;
            }
        }

        if (empty_index < 0) {
            return 0;
        }

        {
            char name[32];
            char path[16];

            if (battle_sound_format_file_name(path, first, second, object, variant) != 0) {
                fn_8025F120(name, battle_voice_path_start);
                fn_8025F0B0(name, path);

                battle_state.slots[empty_index].resource_00 =
                    audio_stream_request_mode1_large(2, 22050, 2, 0, 0, 0, name);
                if (battle_state.slots[empty_index].resource_00 != 0) {
                    battle_state.slots[empty_index].selector_04 = data->selector_00;
                    battle_state.slots[empty_index].first_06 = first;
                    battle_state.slots[empty_index].second_08 = second;
                    battle_state.slots[empty_index].variant_05 = variant;
                    return 1;
                }

                battle_state.slots[empty_index].selector_04 = -1;
                return -1;
            }
        }
    }

    return 0;
}
