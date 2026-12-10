typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef struct { s8 first; s8 second; u16 timer; } Entry;
typedef struct { s32 first; s32 second; s32 timer; } Triplet;
typedef struct { s32 first; s32 second; } Pair;
typedef struct {
    u32 field_00;
    u32 field_04;
    u32 elapsed;
    u16 index;
    u16 field_0E;
    u32 field_10;
    Entry entries[31];
    Pair pairs[31];
} State;
extern State *ship_combo_queue;
static inline s8 merge_first(s8 old, s8 incoming)
{
    s32 average;
    if (old <= 0) return incoming;
    if (incoming <= 0) return old;
    average = (old + incoming) >> 1;
    if (old > incoming) incoming = old;
    incoming = average + (incoming >> 1);
    if (incoming > 7) incoming = 7;
    return incoming;
}
static inline s8 merge_second(s8 old, s8 incoming, s8 first)
{
    s8 merged;
    if (old <= 0) return incoming;
    if (incoming <= 0) return old;
    merged = ((old + incoming) >> 1) - (first * 4);
    if (merged < 15) merged = 15;
    return merged;
}
void ship_timed_queue_merge_track(Triplet *triplets, Pair *pairs)
{
    Entry local[31];
    Pair *pair_destination;
    Entry *source;
    Pair *pair_source;
    s16 i;
    s16 j;
    Entry *destination;
    u16 index;
    u16 elapsed;

    elapsed = ship_combo_queue->elapsed;
    index = ship_combo_queue->index;
    destination = local;
    source = ship_combo_queue->entries;
    for (i = 0; i < 31; i++, source++, destination++) {
        if (source->timer == 0) {
            destination->first = 0;
            destination->second = 0;
            destination->timer = 0;
            break;
        }
        *destination = *source;
    }
    for (j = 0; j < 31 - i; j++, destination++) {
        destination->first = 0;
        destination->second = 0;
        destination->timer = 0;
    }
    source = &local[index];
    destination = ship_combo_queue->entries;
    pair_destination = ship_combo_queue->pairs;
    source->timer -= elapsed;
    if (source->timer == 0) source = &local[index + 1];
    for (i = 0; i < 31; i++, destination++, pair_destination++) {
        u16 old_timer;
        s32 input_timer;
        destination->first = merge_first(source->first, (s8)triplets->first);
        destination->second = merge_second(source->second, (s8)triplets->second, destination->first);
        old_timer = source->timer;
        pair_destination->first = pairs->first;
        pair_destination->second = pairs->second;
        input_timer = triplets->timer;
        if (old_timer == input_timer) {
            destination->timer = old_timer;
            source++;
            triplets++;
            pairs++;
        } else if (old_timer == 0) {
            destination->timer = input_timer;
            break;
        } else if (input_timer == 0) {
            destination->timer = old_timer;
            break;
        } else if (old_timer <= input_timer) {
            triplets->timer = input_timer - old_timer;
            destination->timer = old_timer;
            source++;
        } else {
            destination->timer = input_timer;
            pairs++;
            triplets++;
            source->timer = old_timer - input_timer;
        }
    }
    destination++;
    source++;
    for (j = 0; j < 31 - i; j++, source++, destination++) {
        if (source->timer == 0) {
            destination->first = 0;
            destination->second = 0;
            destination->timer = 0;
            break;
        }
        *destination = *source;
    }
    destination = ship_combo_queue->entries;
    pair_destination = ship_combo_queue->pairs;
    source = destination + 1;
    pair_source = pair_destination + 1;
    for (i = 0; i < 31; i++) {
        if (destination->timer == 0) break;
        if (destination->first == source->first && destination->second == source->second) {
            destination->timer += source->timer;
            source++;
            pair_source++;
        } else {
            destination[1].first = source->first;
            destination[1].second = source->second;
            destination[1].timer = source->timer;
            destination++;
            source++;
            pair_destination[1].first = pair_source->first;
            pair_destination[1].second = pair_source->second;
            pair_destination++;
            pair_source++;
        }
    }
}
