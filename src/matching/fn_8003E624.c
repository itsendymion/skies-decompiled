typedef signed char s8;
typedef signed short s16;

typedef struct BattleMusicPickCategoryState {
    s16 mode;
    s16 value;
} BattleMusicPickCategoryState;

typedef struct BattleMusicPickCategoryObjectState {
    BattleMusicPickCategoryState *state;
} BattleMusicPickCategoryObjectState;

extern void *battle_piece_tasks[];
extern int battle_character_model_name_format(char *out, s16 value, s16 mode);
extern int battle_name_classify_six_pairs(const char *value);
extern s16 battle_action_id_range_group(s16 value);

s16 battle_music_pick_category(void) {
    char name[0x20];
    s8 index;
    s8 result = 0;
    s8 category = 0;

    for (index = 0; index < 12; index++) {
        void *object = battle_piece_tasks[index];

        if (object != 0) {
            BattleMusicPickCategoryObjectState *object_state =
                (BattleMusicPickCategoryObjectState *)((unsigned char *)object + 0x24);
            BattleMusicPickCategoryState *state = object_state->state;

            battle_character_model_name_format(name, state->value, state->mode);

            switch ((s8)battle_name_classify_six_pairs(name)) {
            case 4:
                category = 2;
                break;
            case 5:
                category = 4;
                break;
            }

            switch (battle_action_id_range_group(state->value) - 0x84) {
            case 0:
                result = 6;
                break;
            case 19:
                result = 6;
                break;
            case 23:
                result = 0x0C;
                break;
            case 13:
            case 14:
                result = 0x0C;
                break;
            case 15:
                result = 0x0E;
                break;
            case 8:
            case 20:
            case 21:
                result = 0x12;
                break;
            case 25:
                result = 0x18;
                break;
            case 9:
                result = 0x1A;
                break;
            case 17:
                result = 0x1C;
                break;
            case 26:
            case 31:
            case 36:
            case 41:
                result = 0x22;
                break;
            case 46:
            case 51:
            case 56:
                result = 0x28;
                break;
            case 61:
                result = 0x2E;
                break;
            case 66:
            case 76:
                result = 0x34;
                break;
            case 81:
            case 86:
            case 91:
                result = 0x3A;
                break;
            case 101:
                result = 0x40;
                break;
            case 106:
                result = category == 4 ? 0x1C : 0x46;
                break;
            }

            if (result != 0) {
                index = 14;
            }
        }
    }

    return (s16)(category + result);
}
