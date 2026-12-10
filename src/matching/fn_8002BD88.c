typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef struct Effect {
    s16 target;
    u8 pad2[4];
    s16 kind;
    int amount, other;
} Effect;
typedef struct Stats {
    u8 pad0[6];
    s16 maximum, current, display;
} Stats;
typedef struct Actor {
    u8 pad0[0x1C];
    unsigned int flags;
} Actor;
typedef struct Action {
    int type;
    s16 pad4;
    s16 item;
    u8 pad8[0x18];
} Action;
typedef struct Item {
    u8 pad0[0x15];
    u8 type;
    u8 pad16[0xE];
} Item;
typedef struct Target {
    u8 pad0[8];
    u8 type;
    u8 pad9[7];
} Target;
extern Stats *party_spirit;
extern Actor *battle_members[];
extern int current_battle_phase;
extern s8 acting_battle_slot;
extern Action battle_command_records[];
extern Item enemy_moves[];
extern Target battle_slots[];
extern void (*battle_effect_handlers[])(Effect *, s16);
static inline Item *item_at(int index) { return &enemy_moves[index]; }
static inline s16 capped_add(s16 value, int amount, s16 maximum)
{
    value += amount;
    if (maximum < value)
        value = maximum;
    return value;
}
void battle_effect_apply(Effect *effect)
{
    s16 target = effect->target;
    switch (effect->kind) {
    case 100: {
        s16 value = party_spirit->current;
        value -= effect->amount;
        if (value < 0)
            value = 0;
        party_spirit->current = value;
        party_spirit->display = value;
        break;
    }
    case 101: {
        s16 value =
            capped_add(party_spirit->current, effect->amount, party_spirit->maximum);
        party_spirit->current = value;
        party_spirit->display = value;
        break;
    }
    default:
        if (current_battle_phase == 4) {
            if (battle_members[target]->flags & 0x40) {
                switch (effect->kind) {
                case 4:
                case 6:
                case 8:
                case 10:
                case 13:
                case 62:
                case 68:
                case 69:
                case 70:
                case 71:
                case 72:
                case 73:
                    effect->kind = 0;
                    break;
                case 3:
                case 5:
                case 7:
                case 9:
                case 11:
                case 12:
                case 14:
                case 26:
                    effect->amount = 0;
                    effect->other = 0;
                    return;
                }
            }
            if (battle_members[target]->flags & 0x10) {
                effect->amount = 0;
                effect->other = 0;
                return;
            }
            switch (battle_command_records[acting_battle_slot].type) {
            case 12:
                if ((battle_members[target]->flags & 8) &&
                    (int)item_at(battle_command_records[acting_battle_slot].item + 36)->type == 1) {
                    effect->amount = 0;
                    effect->other = 0;
                    return;
                }
                break;
            case 1:
                if (battle_members[target]->flags & 8) {
                    effect->amount = 0;
                    effect->other = 0;
                    return;
                }
                break;
            case 3:
                switch (battle_slots[target].type) {
                case 4:
                    if (effect->kind == 0) {
                        effect->amount = 0;
                        effect->other = 0;
                        return;
                    }
                    break;
                }
                break;
            }
        }
        if (effect->kind >= 0 && effect->kind <= 78)
            battle_effect_handlers[effect->kind](effect, target);
    }
}
