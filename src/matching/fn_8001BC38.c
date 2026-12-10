typedef signed short s16;

typedef struct StateRecord {
    char pad0[0x2];
    s16 state_2;
} StateRecord;

typedef struct Inner {
    char pad0[0x4c];
    StateRecord *state;
} Inner;

typedef struct Outer {
    char pad0[0x24];
    Inner *inner;
} Outer;

extern s16 battle_action_id_range_group(s16 value);

/* Returns 1 when the actor animation group (battle_action_id_range_group of state +0x02) is
   0x8D, 0x95, 0x97, 0x99, 0x9D or 0xEE, else 0. */
int battle_actor_animation_in_six_groups(Outer *obj) {
    s16 state = battle_action_id_range_group(obj->inner->state->state_2);

    switch (state) {
    case 0x8d:
    case 0x95:
    case 0x97:
    case 0x99:
    case 0x9d:
    case 0xee:
        return 1;
    default:
        return 0;
    }
}
