typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;

typedef struct QueueEntry {
    u8 first;
    u8 second;
    u16 timer;
} QueueEntry;

typedef struct QueueState {
    u32 field_00;
    u16 field_04;
    s16 field_06;
    u32 field_08;
    u16 field_0C;
    u16 field_0E;
    u8 pad_10[4];
    QueueEntry entries[31];
} QueueState;

typedef struct Payload {
    u8 pad_00[4];
    u32 field_04;
    u16 index;
    u8 pad_0A[0x14];
    u8 current_first;
    u8 current_second;
    u8 pad_20[4];
    QueueEntry entries[31];
    u8 pad_A0[0x98];
} Payload;

extern QueueState *ship_combo_queue;

/* Publishes a playback state's progress to the shared queue and, when the
 * queue has a pending list (field_06), reloads the 31 entries from it and
 * restarts playback at entry 0. */
void ship_timed_queue_take_into_payload(Payload *payload) {
    u32 field_04;
    u16 index;
    s32 i;
    s32 count;
    QueueState *state;
    QueueEntry *src;
    QueueEntry *dst;

    field_04 = payload->field_04;
    ship_combo_queue->field_08 = field_04;
    index = payload->index;
    ship_combo_queue->field_0C = index;
    index = payload->index;
    ship_combo_queue->field_0E = payload->entries[index].timer;

    state = ship_combo_queue;
    if (state->field_06 == 0) {
        return;
    }

    count = 0;
    src = state->entries;
    dst = payload->entries;
    for (i = 0; i < 31; i++) {
        *dst = *src;
        /* durations above 180 terminate the list */
        if (src->timer > 0xB4) {
            src->timer = 0;
        }
        if (src->timer == 0) {
            break;
        }
        count++;
        dst++;
        src++;
    }

    /* retail quirk: dst never advances, so only the stop entry is cleared */
    for (i = 0; i < 31 - count; i++) {
        dst->first = 0;
        dst->second = 0;
        dst->timer = 0;
    }

    payload->field_04 = 0;
    ship_combo_queue->field_08 = 0;
    payload->index = 0;
    ship_combo_queue->field_0C = 0;
    payload->current_first = payload->entries[0].first;
    payload->current_second = payload->entries[0].second;
    ship_combo_queue->field_06 = 0;
}
