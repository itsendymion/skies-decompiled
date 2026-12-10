typedef signed char s8;
typedef signed short s16;

typedef struct Fn8003FD40Middle {
    char pad_00[0x10];
    char *value_10;
} Fn8003FD40Middle;

typedef struct Fn8003FD40Object {
    char pad_00[0x24];
    Fn8003FD40Middle *middle_24;
} Fn8003FD40Object;

extern Fn8003FD40Object *battle_character_find_by_id_or_first(s8 index);
extern int battle_name_classify_six_pairs(const char *value);
extern int battle_ma_model_find_first(Fn8003FD40Object **out);
extern int battle_sound_id_from_command_table(Fn8003FD40Object *object, int mode);
extern s16 battle_action_sound_ids[];

int battle_sound_id_for_member_action(int value, int mode) {
    Fn8003FD40Object *object;
    int category;
    s8 category8;
    s16 index;

    object = battle_character_find_by_id_or_first((s8)value);
    category = battle_name_classify_six_pairs(object->middle_24->value_10 + 0x0C);
    if ((s8)category >= 0) {
        if ((s8)category != 2) {
            if ((s8)mode == 4) {
                index = 0x18;
            } else {
                category8 = (s8)category;
                index = (s16)((s8)mode + category8 * 4);
            }
        } else if (battle_ma_model_find_first(&object) != 0) {
            return battle_sound_id_from_command_table(object, mode);
        } else {
            switch ((s8)mode) {
            default:
            case 0:
                index = 0x27;
                break;
            case 1:
                index = 0x27;
                break;
            case 2:
                index = 0x39;
                break;
            case 3:
                index = 0x28;
                break;
            case 4:
                index = 0x19;
                break;
            }
        }
        return battle_action_sound_ids[index];
    }

    return battle_sound_id_from_command_table(object, mode);
}
