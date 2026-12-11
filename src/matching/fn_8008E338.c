typedef signed char s8;
typedef signed short s16;

typedef struct BattleSlotsRouteAllExceptState {
    char pad_00[0x10];
    void (*callback_10)(void);
} BattleSlotsRouteAllExceptState;

typedef struct BattleSlotsRouteAllExceptObject {
    char pad_00[0x24];
    BattleSlotsRouteAllExceptState* state_24;
} BattleSlotsRouteAllExceptObject;

extern BattleSlotsRouteAllExceptObject* battle_piece_tasks[];
extern s16 battle_turn_wait_bits;

extern int battle_slot_is_able(s8 index);
extern void battle_slot_callback_routing(void);

void battle_slots_route_all_except(int excluded) {
    int index;

    for (index = 0; index < 12; index++) {
        if (index != excluded && battle_slot_is_able((s8)index) != 0) {
            battle_piece_tasks[index]->state_24->callback_10 = battle_slot_callback_routing;
            battle_turn_wait_bits |= 1 << index;
        }
    }
}
