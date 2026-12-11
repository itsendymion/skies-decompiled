typedef signed char s8;
typedef signed short s16;

typedef struct BattleRouteKeyClassifyEntry {
    int key;
    int value;
} BattleRouteKeyClassifyEntry;

extern const BattleRouteKeyClassifyEntry battle_route_key_steps[];

int battle_route_key_classify(int selector, int key)
{
    int current;
    int index;
    int value;

    index = 0;
    switch ((s16)selector) {
    case 0x1D:
        goto case_1d;
    default:
        goto done;
    }

    goto loop_check;

loop_body:
    if (current == battle_route_key_steps[index].key) {
        value = battle_route_key_steps[(s8)index].key;
        return value >= 0x127 ? 2 : 1;
    }
    index++;

loop_check:
    if (battle_route_key_steps[index].key >= 0) {
        goto loop_body;
    }

done:
    return 0;

case_1d:
    current = (s16)key;
    goto loop_check;
}
