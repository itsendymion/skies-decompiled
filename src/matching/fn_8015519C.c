typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShipCombinationStartInputQueueEntry {
    u8 kind_00;
    u8 level_01;
    u16 id_02;
} ShipCombinationStartInputQueueEntry;

typedef struct ShipCombinationStartInputQueuePair {
    s32 first_00;
    s32 second_04;
} ShipCombinationStartInputQueuePair;

typedef struct ShipCombinationStartInputQueueState {
    s32 count_00;
    char pad_04[0x10];
    ShipCombinationStartInputQueueEntry entries_14[0x1F];
    ShipCombinationStartInputQueuePair pairs_90[0x1F];
} ShipCombinationStartInputQueueState;

typedef struct ShipCombinationStartInputQueueSource {
    char pad_00[0x24];
    ShipCombinationStartInputQueueEntry entries_24[0x1F];
    ShipCombinationStartInputQueuePair pairs_A0[0x1F];
} ShipCombinationStartInputQueueSource;

typedef struct ShipCombinationStartInputQueueOwner {
    char pad_00[0x24];
    ShipCombinationStartInputQueueSource *source_24;
} ShipCombinationStartInputQueueOwner;

extern u8 event_flag_bits[];
extern ShipCombinationStartInputQueueState *ship_combo_queue;

extern s32 rumble_default_channel(ShipCombinationStartInputQueueEntry *entries, s32 unused, ShipCombinationStartInputQueuePair *pairs);
extern ShipCombinationStartInputQueueOwner *ship_timed_queue_task_create(s32 owner, s32 first, s32 second);

void ship_combination_start_input_queue(s32 first, s32 second)
{
    ShipCombinationStartInputQueueEntry *entry = ship_combo_queue->entries_14;
    ShipCombinationStartInputQueuePair *pair = ship_combo_queue->pairs_90;
    ShipCombinationStartInputQueuePair *source_pair;
    ShipCombinationStartInputQueueEntry *source_entry;
    ShipCombinationStartInputQueueSource *source;
    s32 i;
    s32 unused;

    if (*(u32 *)(event_flag_bits + 0x88) & 0x10) {
        source = ship_timed_queue_task_create(rumble_default_channel(entry, unused, pair), first, second)->source_24;
        source_entry = source->entries_24;
        source_pair = source->pairs_A0;
        for (i = 0; i < 0x1F; i++) {
            entry->kind_00 = source_entry->kind_00;
            entry->level_01 = source_entry->level_01;
            entry->id_02 = source_entry->id_02;
            pair->first_00 = source_pair->first_00;
            pair->second_04 = source_pair->second_04;
            if (entry->id_02 == 0) {
                break;
            }
            entry++;
            source_entry++;
            pair++;
            source_pair++;
        }
    } else {
        ShipCombinationStartInputQueueEntry *clear = ship_combo_queue->entries_14;
        ShipCombinationStartInputQueuePair *zero = ship_combo_queue->pairs_90;

        for (i = 0; i < 0x1F; i++, clear++, zero++) {
            clear->kind_00 = 0;
            clear->level_01 = 0;
            clear->id_02 = 0;
            zero->first_00 = 0;
            zero->second_04 = 0;
        }
        ship_combo_queue->count_00 = 0;
    }
}
