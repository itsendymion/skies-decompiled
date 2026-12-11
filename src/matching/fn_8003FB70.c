typedef signed char s8;
typedef signed short s16;

typedef struct BattleRouteEventCreateForStateInner {
    s8 selector00;
    char pad01[5];
    s16 state06;
} BattleRouteEventCreateForStateInner;

typedef struct BattleRouteEventCreateForStateMiddle {
    char pad00[0x4C];
    BattleRouteEventCreateForStateInner *inner4C;
} BattleRouteEventCreateForStateMiddle;

typedef struct BattleRouteEventCreateForStateObject {
    char pad00[0x24];
    BattleRouteEventCreateForStateMiddle *middle24;
} BattleRouteEventCreateForStateObject;

typedef struct BattleRouteEventCreateForStateGlobal {
    char pad00[0x70];
    s16 selector70;
} BattleRouteEventCreateForStateGlobal;

extern BattleRouteEventCreateForStateGlobal battle_state;

extern int battle_sound_id_for_member_action(int selector, int mode);
extern void *sound_effect_play(int kind, int selector, int value);
extern void sound_handle_set_volume(void *object, int value);

void battle_route_event_create_for_state(BattleRouteEventCreateForStateObject *object, int selector) {
    BattleRouteEventCreateForStateInner *inner = object->middle24->inner4C;
    int mode = 0;
    int value;
    void *result;

    switch (inner->state06) {
    case 13:
        mode = 2;
        break;
    case 12:
        mode = 4;
        break;
    }

    if ((s8)mode != 4) {
        value = battle_sound_id_for_member_action((s8)selector, mode);
    } else {
        value = battle_sound_id_for_member_action(inner->selector00, mode);
    }

    result = sound_effect_play(0, (s8)battle_state.selector70, (s8)value);
    if (result != 0) {
        sound_handle_set_volume(result, -16);
    }
}
