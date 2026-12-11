typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShipMenuEntriesAnimatePair {
    f32 first;
    f32 second;
} ShipMenuEntriesAnimatePair;

typedef struct ShipMenuEntriesAnimateState {
    s16 remaining_00;
    char pad_02[0x06];
    f32 level_08;
    s16 enabled_0C[3];
    char pad_12[0x02];
    ShipMenuEntriesAnimatePair pairs_14[6];
} ShipMenuEntriesAnimateState;

extern const f32 lbl_80349534;
extern const f32 lbl_80349544;
extern const f32 lbl_80349550;
extern const f32 lbl_80349554;
extern const f32 lbl_80349558;
extern const f32 lbl_8034955C;
extern const f32 lbl_80349560;

void ship_menu_entries_animate(ShipMenuEntriesAnimateState *state)
{
    f32 limit = lbl_80349534;
    s32 i;
    s32 remaining;
    f32 target_first;
    f32 target_second;
    f32 target_third;
    f32 target_fourth;
    f32 previous;
    f32 speed;

    if (limit > state->level_08) {
        state->level_08 += lbl_80349550;
        if (limit < state->level_08) {
            state->level_08 = limit;
        }
    }

    remaining = state->remaining_00;
    i = 0;
    do {
        if (state->enabled_0C[i] != 0) {
            if (remaining == 0) {
                target_fourth = speed = lbl_80349554;
                target_first = lbl_80349544;
                target_second = lbl_80349558;
                target_third = lbl_80349534;
            } else {
                target_first = target_second = target_third = target_fourth = lbl_80349560;
                speed = lbl_8034955C;
            }

            previous = state->pairs_14[i].first;
            if (target_first != previous) {
                state->pairs_14[i].first = previous + lbl_80349544 / speed;
                previous -= target_first;
                if (lbl_80349560 < previous * (state->pairs_14[i].first - target_first)) {
                    state->pairs_14[i].second += lbl_80349558 / speed;
                    state->pairs_14[i + 3].first += lbl_80349534 / speed;
                    state->pairs_14[i + 3].second += lbl_80349554 / speed;
                } else {
                    state->pairs_14[i].first = target_first;
                    state->pairs_14[i].second = target_second;
                    state->pairs_14[i + 3].first = target_third;
                    state->pairs_14[i + 3].second = target_fourth;
                }
            }
            remaining--;
        }
        i++;
    } while (i < 3);
}
