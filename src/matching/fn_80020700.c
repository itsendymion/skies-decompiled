typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80020700State Fn80020700State;
typedef struct Fn80020700Inner Fn80020700Inner;
typedef struct Fn80020700Owner Fn80020700Owner;

struct Fn80020700State {
    u8 pad_00[0x20C];
    s16 selector_20C;
    s16 value_20E;
};

struct Fn80020700Inner {
    u8 pad_00[0x4C];
    Fn80020700State* state_4C;
};

struct Fn80020700Owner {
    u8 pad_00[0x24];
    Fn80020700Inner* inner_24;
};

extern u32 battle_route_key_classify(s16 selector, s16 value);
extern int battle_character_action_motion_id(void* object, s16 mode, s16 value);

int battle_actor_route_available(s16 arg0, s16 arg1, Fn80020700Owner* owner) {
    Fn80020700State* state = owner->inner_24->state_4C;

    switch (state->selector_20C) {
    case 0x1D:
        if (battle_route_key_classify(0x1D, state->value_20E) != 0) {
            return 1;
        }
        break;
    default:
        break;
    }

    if (arg0 != 0x18) {
        return 0;
    }

    {
        int first = battle_character_action_motion_id(owner, 21, -1);
        int second = battle_character_action_motion_id(owner, arg0, arg1);

        return (s16)first == (s16)second;
    }
}
