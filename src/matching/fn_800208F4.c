typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800208F4State Fn800208F4State;
typedef struct Fn800208F4Inner Fn800208F4Inner;
typedef struct Fn800208F4Owner Fn800208F4Owner;
typedef struct Fn800208F4Record Fn800208F4Record;
typedef struct Fn800208F4FallbackInner Fn800208F4FallbackInner;
typedef struct Fn800208F4FallbackRoot Fn800208F4FallbackRoot;

struct Fn800208F4State {
    s8 index_00;
    u8 pad_01[0x13];
    s16 value_14;
    s16 value_16;
    u8 pad_18[0xD4];
    u32 flags_EC;
    u8 pad_F0[0xEC];
    void* field_1DC;
    u8 pad_1E0[0x2C];
    s16 selector_20C;
    s16 value_20E;
};

struct Fn800208F4Inner {
    u8 pad_00[0x4C];
    Fn800208F4State* state_4C;
};

struct Fn800208F4Owner {
    u8 pad_00[0x24];
    Fn800208F4Inner* inner_24;
};

struct Fn800208F4Record {
    u8 pad_00[0x0E];
    s8 flag_0E;
    u8 pad_0F[0x11];
};

struct Fn800208F4FallbackInner {
    u8 pad_00[0x6E];
    s16 value_6E;
};

struct Fn800208F4FallbackRoot {
    u8 pad_00[0x24];
    Fn800208F4FallbackInner* inner_24;
};

extern u32 battle_route_key_classify(s16 selector, s16 value);
extern int battle_item_mapped_value(s16 value);
extern int battle_character_action_motion_id(void* object, s16 mode, s16 value);
extern Fn800208F4Record battle_command_records[];
extern Fn800208F4FallbackRoot* lbl_80347394;

/* Shared target predicate also recovered in battle_actor_route_state_eligible. */
static inline int same_target(Fn800208F4Owner *owner, Fn800208F4State *state, s16 first, s16 second) {
    int first_result, second_result;
    switch (state->selector_20C) {
    case 0x1D:
        if (battle_route_key_classify(0x1D, state->value_20E) != 0) return 1;
        break;
    default: break;
    }
    if (first != 0x18) return 0;
    first_result = battle_character_action_motion_id(owner, 21, -1);
    second_result = battle_character_action_motion_id(owner, first, second);
    if ((s16)first_result != (s16)second_result) goto comparison_failed;
    return 1;
comparison_failed:
    return 0;
}
/* Preserve the full-width lookup result; the caller performs the 16-bit store. */
static inline int resolve_value(Fn800208F4Owner *owner, s16 value) {
    if (owner->inner_24->state_4C->field_1DC != 0) return battle_item_mapped_value(value);
    if (lbl_80347394 != 0) return lbl_80347394->inner_24->value_6E;
    return 0;
}
void battle_actor_substitute_action(s16 *first, s16 *second, Fn800208F4Owner *owner) {
    Fn800208F4State *state = owner->inner_24->state_4C;
    if (state->flags_EC & 0x8000) return;
    switch (*first) {
    case 0x18:
        if (same_target(owner, state, *first, *second)) {
            state->flags_EC |= 0x8000U;
            state->value_14 = *first;
            state->value_16 = *second;
            if (state->flags_EC & 0x200000) *first = 0x16;
            else *first = 0x15;
            *second = -1;
        }
        break;
    case 0x19:
        state->flags_EC |= 0x8000U;
        state->value_14 = 0x18;
        state->value_16 = resolve_value(owner, *second);
        *first = 0x10;
        if (battle_command_records[state->index_00].flag_0E != 0) *first = 0x17;
        *second = -1;
        break;
    case 0x1D:
        if (battle_route_key_classify(0x1D, *second) != 0) {
            state->flags_EC |= 0x8000U;
            state->value_14 = 0x18;
            state->value_16 = resolve_value(owner, *second);
        }
        break;
    }
}
