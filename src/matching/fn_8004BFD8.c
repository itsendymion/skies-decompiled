typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn8004BFD8State {
    u8 pad_00[0xEC];
    u32 flags_EC;
    u32 flags_F0;
} Fn8004BFD8State;

typedef struct Fn8004BFD8Owner {
    u8 pad_00[0x4C];
    Fn8004BFD8State* state_4C;
} Fn8004BFD8Owner;

typedef struct Fn8004BFD8Object {
    u8 pad_00[0x24];
    Fn8004BFD8Owner* owner_24;
} Fn8004BFD8Object;

typedef struct Fn8004BFD8SourceState {
    u8 pad_00[0x5A];
    u8 index_5A;
} Fn8004BFD8SourceState;

typedef struct Fn8004BFD8SourceOwner {
    u8 pad_00[0x4C];
    Fn8004BFD8SourceState* state_4C;
} Fn8004BFD8SourceOwner;

typedef struct Fn8004BFD8Source {
    u8 pad_00[0x24];
    Fn8004BFD8SourceOwner* owner_24;
} Fn8004BFD8Source;

Fn8004BFD8Object* battle_character_find_by_id_or_first(int index);
int battle_character_start_action_motion(Fn8004BFD8Object* object, int action, int slot);

void battle_character_enable_action_state(Fn8004BFD8Source* source) {
    Fn8004BFD8Object* object;
    Fn8004BFD8State* state;

    object = battle_character_find_by_id_or_first(source->owner_24->state_4C->index_5A);
    state = object->owner_24->state_4C;
    state->flags_F0 |= 0x00400000;
    state->flags_EC |= 1;

    if (battle_character_start_action_motion(object, 0x20, -1) == 0 &&
        battle_character_start_action_motion(object, 0xB, -1) == 0) {
        state->flags_EC &= ~1U;
    }
}
