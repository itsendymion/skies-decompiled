typedef signed char s8;
typedef signed short s16;

typedef struct Fn8003FB70Inner {
    s8 selector00;
    char pad01[5];
    s16 state06;
} Fn8003FB70Inner;

typedef struct Fn8003FB70Middle {
    char pad00[0x4C];
    Fn8003FB70Inner *inner4C;
} Fn8003FB70Middle;

typedef struct Fn8003FB70Object {
    char pad00[0x24];
    Fn8003FB70Middle *middle24;
} Fn8003FB70Object;

typedef struct Fn8003FB70Global {
    char pad00[0x70];
    s16 selector70;
} Fn8003FB70Global;

extern Fn8003FB70Global battle_state;

extern int battle_sound_id_for_member_action(int selector, int mode);
extern void *sound_effect_play(int kind, int selector, int value);
extern void sound_handle_set_volume(void *object, int value);

void battle_route_event_create_for_state(Fn8003FB70Object *object, int selector) {
    Fn8003FB70Inner *inner = object->middle24->inner4C;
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
