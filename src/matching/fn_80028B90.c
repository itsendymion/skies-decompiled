typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleFrameCounterPhaseEntry {
    u8 pad_00[4];
    s16 kind_04;
    s16 index_06;
    u8 pad_08[2];
    s8 active_0A;
} BattleFrameCounterPhaseEntry;

typedef struct BattleFrameCounterPhaseItem {
    u8 pad_00[0x15];
    s8 group_15;
    u8 pad_16[0x1A];
} BattleFrameCounterPhaseItem;

typedef struct BattleFrameCounterPhaseSpell {
    u8 pad_00[0x12];
    s8 group_12;
    u8 pad_13[0x11];
} BattleFrameCounterPhaseSpell;

extern s32 current_battle_phase;
extern s32 battle_frame_counter;
extern BattleFrameCounterPhaseItem magic_records[];
extern BattleFrameCounterPhaseSpell item_records[];

extern BattleFrameCounterPhaseEntry *battle_log_message_step(void);

/* Phase of a frame counter: first below 39, second below 78 (or limit), third after. */
static inline s32 phase(s32 counter, s32 limit, s32 first, s32 second, s32 third)
{
    if (counter >= 0 && counter < 39) {
        return first;
    }
    if (counter >= 39 && counter < limit) {
        return second;
    }
    return third;
}

s32 battle_frame_counter_phase(void)
{
    BattleFrameCounterPhaseEntry *entry;
    s32 counter;

    switch (current_battle_phase) {
    case 1:
        return 0;
    case 4:
        entry = battle_log_message_step();
        if (entry == 0) {
            battle_frame_counter = 0;
            return 1;
        }
        counter = ++battle_frame_counter;
        if (entry->active_0A == 1) {
            switch (entry->kind_04) {
            case 9:
                return phase(counter, 78, 3, 2, 2);
            case 13:
                switch (item_records[entry->index_06].group_12) {
                case 0x22:
                case 0x23:
                    return phase(counter, 78, 3, 2, 2);
                default:
                    if (battle_frame_counter >= 0 && battle_frame_counter < 78) {
                        return 3;
                    }
                    return 3;
                }
            case 12:
                switch (magic_records[entry->index_06].group_15) {
                case 0x29:
                    return phase(counter, 117, 3, 3, 2);
                default:
                    return phase(counter, 78, 2, 4, 3);
                }
            default:
                return phase(battle_frame_counter, 78, 2, 4, 3);
            }
        }
        if (counter >= 0 && counter < 78) {
            return 3;
        }
        return 3;
    default:
        return 1;
    }
}
