typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn800839D8Actor Fn800839D8Actor;

typedef struct BattleBoardCollectCandidatesCell {
    u8 pad_00[0x0C];
    u8 x_0C;
    u8 y_0D;
} BattleBoardCollectCandidatesCell;

typedef struct BattleBoardCollectCandidatesObject {
    u8 pad_00[0x24];
    BattleBoardCollectCandidatesCell *payload_24;
} BattleBoardCollectCandidatesObject;

typedef struct BattleBoardCollectCandidatesEntry {
    s8 index_00;
    u8 pad_01[3];
    s32 distance_04;
    s32 cost_08;
} BattleBoardCollectCandidatesEntry;

extern BattleBoardCollectCandidatesObject *battle_piece_tasks[];
extern Fn800839D8Actor *battle_members[];

extern s32 battle_record_is_able(Fn800839D8Actor *actor);
extern void battle_piece_distance_and_cost(s32 unused, BattleBoardCollectCandidatesEntry *result, s32 index, Fn800839D8Actor *actor, s8 x, s8 y);
extern void game_qsort(void *base, u32 count, u32 size, s32 (*compare)(const void *, const void *));
extern s32 sort_compare_second_word(const void *a, const void *b);

static inline s32 fn_800839D8_first_slot(s32 flags)
{
    s32 start;

    start = 4;
    if (flags & 1) {
        start = 0;
    }
    return start;
}

void battle_board_collect_candidates(s32 index, BattleBoardCollectCandidatesEntry *entries, s32 flags)
{
    s32 last;
    Fn800839D8Actor **slot;
    s8 y;
    s8 x;
    s32 i;
    Fn800839D8Actor *actor;
    BattleBoardCollectCandidatesEntry *entry;
    u32 start;

    start = fn_800839D8_first_slot(flags);
    last = 3;
    if (flags & 2) {
        last = 11;
    }
    entry = entries;
    x = battle_piece_tasks[index]->payload_24->x_0C;
    y = battle_piece_tasks[index]->payload_24->y_0D;
    i = start;
    slot = &battle_members[start];
    do {
        if (i != index) {
            actor = *slot;
            if (battle_record_is_able(actor)) {
                battle_piece_distance_and_cost(index, entry, i, actor, x, y);
                entry->index_00 = i;
                entry++;
            }
        }
        i++;
        slot++;
    } while (i <= last);
    game_qsort(entries, 12, sizeof(BattleBoardCollectCandidatesEntry), sort_compare_second_word);
}
