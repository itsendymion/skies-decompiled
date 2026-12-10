/* The four tables are this unit's initialised .data statics, pooled through
 * the unit's section base (retail ship_combination_pool, 0x3C0 bytes).  Their contents
 * are extracted game data, generated from the local retail image by
 * config/GEAE8P/generated_data.json. */
#include "generated/battle_802E6B30.h"

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct State { s32 active; u8 unknown[2]; s16 counter; } State;
typedef struct Triplet { s32 first; s32 second; s32 timer; } Triplet;
typedef struct Pair { s32 first; s32 second; } Pair;

static Triplet s_records[44] = TBL_RECORDS;
static s8 s_input[72][3] = TBL_INPUT;
static s8 s_rows[24][3] = TBL_ROWS;
static s8 s_selection[72][2] = TBL_SELECTION;

extern State *ship_combo_queue;
extern void ship_combination_start_input_queue(Triplet *triplets, Pair *pairs);
extern void ship_timed_queue_merge_track(Triplet *triplets, Pair *pairs);

void ship_combination_start(s32 index)
{
    s8 *input = s_input[index];
    s8 *row0;
    s8 *row1;
    Triplet triplet_buffer[4];
    Pair pair_buffer[4];
    Triplet *triplets = triplet_buffer;
    Pair *pairs = pair_buffer;

    triplets[0] = s_records[input[0]];
    row0 = s_rows[s_selection[index][0]];
    row1 = s_rows[s_selection[index][1]];
    pairs[0].first = row0[0];
    pairs[0].second = row1[0];
    triplets[1] = s_records[input[1]];
    pairs[1].first = row0[1];
    pairs[1].second = row1[1];
    triplets[2] = s_records[input[2]];
    pairs[2].first = row0[2];
    pairs[2].second = row1[2];
    triplets[3].first = 0;
    triplets[3].second = 0;
    triplets[3].timer = 0;
    pairs[3].first = 0;
    pairs[3].second = 0;

    if (ship_combo_queue->active == 0) {
        ship_combo_queue->active = 1;
        ship_combination_start_input_queue(triplets, pairs);
    } else {
        if (ship_combo_queue->counter == 0) {
            ship_timed_queue_merge_track(triplets, pairs);
        }
        ship_combo_queue->counter++;
    }
}
