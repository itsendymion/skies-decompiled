typedef signed char s8;
typedef signed short s16;
typedef struct Data { char reserved[6]; s16 state; } Data;
typedef struct Body { char reserved[0x4C]; Data *data; } Body;
typedef struct Actor { char reserved[0x24]; Body *body; } Actor;
typedef struct Slot { char reserved[9]; s8 ready; char reservedA[6]; } Slot;
extern Slot battle_slots[];
extern s16 battle_slot_wait_counters[];
extern int current_battle_phase;
extern Actor *battle_character_find_by_id_or_first(s8);
extern int battle_resources_ready(void);
int battle_slot_readiness_filter(int index, int mode) {
    Body *body = battle_character_find_by_id_or_first((s8)index)->body;
    int result = battle_slots[index].ready;
    s16 state = body->data->state;
    if (result) {
        switch (mode) {
        case 0: case 1: case 2: case 3:
            if (state != 2 && state != 7 && state != 11 && state != 32 && state != 13) result = -1;
            break;
        case 4:
            if (state != 3 && state != 6) result = -1;
            break;
        case 5: case 6: case 17:
            if (state != 4 && state != 8) result = -1;
            break;
        case 7: if (state != 5) result = -1; break;
        case 8: if (state != 12) result = -1; break;
        case 9: if (state != 17) result = -1; break;
        case 10: if (state != 20) result = -1; break;
        case 18:
            if (state != 11 && state != 32 && state != 13 && state != 12) result = -1;
            break;
        case 11: case 12: case 13: case 14: case 15: case 16:
        case 19: case 20: case 21: case 22: break;
        }
    }
    if (!result && battle_resources_ready() == 1 && current_battle_phase != 4) {
        if (battle_slot_wait_counters[index]++ > 30) {
            if (battle_slot_wait_counters[index] > 240) {
                battle_slot_wait_counters[index] = 0;
                battle_slots[index].ready = 1;
                return 1;
            }
        }
    }
    return result;
}
