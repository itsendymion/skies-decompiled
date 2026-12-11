typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActiveStateEventPublishState {
    s8 selector_00;
    char pad_01[3];
    u8 object_index_04;
    char pad_05[1];
    s16 mode_06;
    char pad_08[0x40];
    s8 selector_48;
    s16 state_4A;
    char pad_4C[0xA0];
    u32 flags_EC;
} BattleActiveStateEventPublishState;

typedef struct BattleActiveStateEventPublishMiddle {
    char pad_00[0x4C];
    BattleActiveStateEventPublishState *state_4C;
} BattleActiveStateEventPublishMiddle;

typedef struct BattleActiveStateEventPublishObject {
    char pad_00[0x24];
    BattleActiveStateEventPublishMiddle *middle_24;
} BattleActiveStateEventPublishObject;

typedef struct BattleActiveStateEventPublishGlobal {
    char pad_00[0x70];
    s16 selector_70;
} BattleActiveStateEventPublishGlobal;

extern BattleActiveStateEventPublishGlobal battle_state;

extern BattleActiveStateEventPublishObject *battle_character_find_by_id(u8 index);
extern int battle_actor_state_allows_mode(BattleActiveStateEventPublishObject *object);
extern int battle_sound_id_for_member_action(int selector, int mode);
extern void *sound_effect_play(int kind, int selector, int value);

void battle_active_state_event_publish(BattleActiveStateEventPublishObject *object) {
    BattleActiveStateEventPublishState *state = object->middle_24->state_4C;
    int mode = 0;

    if ((state->flags_EC & 0x100000u) == 0) {
        int value;

        {
            BattleActiveStateEventPublishObject *source = battle_character_find_by_id(state->object_index_04);

            if (source != 0 && battle_actor_state_allows_mode(source) != 0) {
                mode = 1;
            }
        }

        if (mode != 0) {
            value = battle_sound_id_for_member_action(0, 0);
        } else {
            switch (state->state_4A) {
            case 4:
            case 9:
                mode = 0;
                break;
            case 5:
            case 10:
                mode = 1;
                break;
            case 8:
                mode = 3;
                break;
            default:
                return;
            }

            if ((state->flags_EC & 0x20u) != 0) {
                return;
            }

            if ((state->flags_EC & 0x40u) != 0) {
                mode = 4;
            }

            if ((s8)mode != 4) {
                value = battle_sound_id_for_member_action(state->selector_48, mode);
            } else {
                value = battle_sound_id_for_member_action(state->selector_00, mode);
            }
        }

        sound_effect_play(0, (s8)battle_state.selector_70, (s8)value);
    }
}
