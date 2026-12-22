typedef signed char s8;
typedef signed short s16;

typedef struct BattleSoundFormatFileNameValue {
    char pad_00[0x0C];
    s8 mode_0C;
    char pad_0D[0x23];
    void *resource_30;
} BattleSoundFormatFileNameValue;

typedef struct BattleSoundFormatFileNamePayload {
    char pad_00[2];
    s16 state_02;
    char pad_04[0x294];
    int field_298;
} BattleSoundFormatFileNamePayload;

typedef struct BattleSoundFormatFileNameInner {
    char pad_00[0x10];
    BattleSoundFormatFileNameValue *value_10;
    char pad_14[0x38];
    BattleSoundFormatFileNamePayload *payload_4C;
} BattleSoundFormatFileNameInner;

typedef struct BattleSoundFormatFileNameObject {
    char pad_00[0x24];
    BattleSoundFormatFileNameInner *inner_24;
} BattleSoundFormatFileNameObject;

extern char battle_stv_strings[];
__declspec(section ".sdata2") extern const char battle_sound_path_start[];
__declspec(section ".sdata2") extern const char battle_sound_format_file_name_format1[];
__declspec(section ".sdata2") extern const char battle_sound_format_file_name_format2[];
extern void *battle_character_tasks[12];

extern int battle_match_list_predicate(void *value, s16 first, s16 second,
                       int arg3, int arg4, int arg5, int arg6);
extern int battle_object_is_ma_model(void *value);
extern int battle_name_classify_six_pairs(void *value);
extern s16 battle_action_id_range_group(s16 value);
extern s16 battle_selector_mode_code(s16 value);
extern s16 battle_sound_series1_for_level(BattleSoundFormatFileNameObject *object);
extern s16 battle_sound_series2_for_level(BattleSoundFormatFileNameObject *object);
extern s16 battle_sound_series3_for_level(BattleSoundFormatFileNameObject *object);
extern s16 battle_sound_series4_for_level(BattleSoundFormatFileNameObject *object);
extern s16 battle_sound_id_for_actor_action(BattleSoundFormatFileNameObject *object);
extern void fn_8025CB24(char *dst, const char *format, ...);
extern void fn_8025F120(char *dst, const char *src);

static inline s8 resource_mode(void) {
    BattleSoundFormatFileNameObject **entry = (BattleSoundFormatFileNameObject **)battle_character_tasks;
    s8 index;
    for (index = 0; index < 12; entry++, index++) {
        if (*entry != 0 && battle_object_is_ma_model(*entry) == 0) {
            switch ((s8)battle_name_classify_six_pairs(&(*entry)->inner_24->value_10->mode_0C)) {
            case 3: return 0;
            case 4: return 1;
            case 5: return 2;
            }
        }
    }
    return 0;
}

static inline s16 mapped_primary(BattleSoundFormatFileNameObject *object) {
    BattleSoundFormatFileNamePayload *payload = object->inner_24->payload_4C;
    s16 state = battle_action_id_range_group(payload->state_02);
    s16 mapped;

    switch (state) {
    case 0x63:
    case 0x88:
        mapped = 0x15E0;
        break;
    case 0x4D:
    case 0x9A:
        mapped = 0x15E1;
        break;
    case 0x17:
        mapped = 0x15E4;
        break;
    case 0x46:
        mapped = 0x15EE;
        break;
    case 0xEE:
        mapped = 0x15F5;
        break;
    default:
        mapped = (s16)(payload->state_02 + 0x1560);
        break;
    }

    return mapped;
}

static inline s16 mapped_secondary(BattleSoundFormatFileNameObject *object) {
    BattleSoundFormatFileNamePayload *payload = object->inner_24->payload_4C;
    s16 state = battle_action_id_range_group(payload->state_02);
    s16 mapped;

    switch (state) {
    case 0x88:
    case 0x63:
        mapped = 0x157C;
        break;
    case 0x4D:
    case 0x9A:
        mapped = 0x157D;
        break;
    case 0x97:
        mapped = 0x1580;
        break;
    case 0x98:
        mapped = 0x1588;
        break;
    case 0x46:
        mapped = 0x158A;
        break;
    case 0xEE:
        mapped = 0x1591;
        break;
    default:
        mapped = (s16)(payload->state_02 + 0x14FC);
        break;
    }

    return mapped;
}

int battle_sound_format_file_name(char *dst, s16 first, s16 second,
                BattleSoundFormatFileNameObject *object, s8 variant) {
    char *base = battle_stv_strings;
    BattleSoundFormatFileNamePayload *payload = object->inner_24->payload_4C;
    char path[8];

    fn_8025F120(path, battle_sound_path_start);

    switch (variant) {
    case 0:
        fn_8025CB24(dst, base + 0xAC, second, path);
        return 1;

    case 1:
        if (battle_match_list_predicate(object->inner_24->value_10->resource_30, first, second,
                        0x3B, 3, 2, payload->field_298) == 0) {
            break;
        }

        switch (first) {
        case 0x18:

            if (second == 0x3D) {
                s8 mode = resource_mode();

                fn_8025CB24(dst, battle_sound_format_file_name_format1,
                            mode * 100 + 0x1CD, path);
            } else {
                fn_8025CB24(dst, base + 0xAC, second, path);
            }
            return 1;
        }
        return 0;

    case 2:
    case 3:
    case 4:
    case 5:
    case 9:
        if (battle_match_list_predicate(object->inner_24->value_10->resource_30, first, second,
                        0x3B, 3, 2, payload->field_298) == 0) {
            break;
        }

        switch (first) {
        case 0x1D:
            {
                s16 value = battle_selector_mode_code(second);
                if (value < 0) {
                    return 0;
                }
                fn_8025CB24(dst, base + 0xB8, value, path);
            }
            return 1;

        case 0x0E:
            fn_8025CB24(dst, base + 0xB8, mapped_primary(object), path);
            return 1;

        case 0x14:
            {
                s16 value = battle_sound_series4_for_level(object);
                if (value < 0) {
                    return 0;
                }
                fn_8025CB24(dst, battle_sound_format_file_name_format2, value, path);
            }
            return 1;

        case 0x1A:
        case 0x1B:
        case 0x1C:
            {
                s16 value = battle_sound_id_for_actor_action(object);

                if (value < 0) {
                    return 0;
                }

                if (value >= 0x1388) {
                    fn_8025CB24(dst, base + 0xC4, value, path);
                } else {
                    fn_8025CB24(dst, battle_sound_format_file_name_format2, value, path);
                }
            }
            return 1;

        case 0x1E:
            fn_8025CB24(dst, base + 0xB8, mapped_secondary(object), path);
            return 1;

        default:
            return 0;
        }

    case 6:
        {
            s16 value = battle_sound_series3_for_level(object);
            if (value < 0) {
                return 0;
            }
            fn_8025CB24(dst, battle_sound_format_file_name_format2, value, path);
        }
        return 1;

    case 7:
        {
            s16 value = battle_sound_series2_for_level(object);
            if (value < 0) {
                return 0;
            }
            fn_8025CB24(dst, battle_sound_format_file_name_format2, value, path);
        }
        return 1;

    case 8:
        {
            s16 value = battle_sound_series1_for_level(object);
            if (value < 0) {
                return 0;
            }
            fn_8025CB24(dst, battle_sound_format_file_name_format2, value, path);
        }
        return 1;

    default:
        break;
    }
    return 0;
}
