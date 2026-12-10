typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8015519CEntry {
    u8 kind_00;
    u8 level_01;
    u16 id_02;
} Fn8015519CEntry;

typedef struct Fn8015519CPair {
    s32 first_00;
    s32 second_04;
} Fn8015519CPair;

typedef struct Fn8015519CState {
    s32 count_00;
    char pad_04[0x10];
    Fn8015519CEntry entries_14[0x1F];
    Fn8015519CPair pairs_90[0x1F];
} Fn8015519CState;

typedef struct Fn8015519CSource {
    char pad_00[0x24];
    Fn8015519CEntry entries_24[0x1F];
    Fn8015519CPair pairs_A0[0x1F];
} Fn8015519CSource;

typedef struct Fn8015519COwner {
    char pad_00[0x24];
    Fn8015519CSource *source_24;
} Fn8015519COwner;

extern u8 event_flag_bits[];
extern Fn8015519CState *ship_combo_queue;

extern s32 rumble_default_channel(Fn8015519CEntry *entries, s32 unused, Fn8015519CPair *pairs);
extern Fn8015519COwner *ship_timed_queue_task_create(s32 owner, s32 first, s32 second);

void ship_combination_start_input_queue(s32 first, s32 second)
{
    Fn8015519CEntry *entry = ship_combo_queue->entries_14;
    Fn8015519CPair *pair = ship_combo_queue->pairs_90;
    Fn8015519CPair *source_pair;
    Fn8015519CEntry *source_entry;
    Fn8015519CSource *source;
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
        Fn8015519CEntry *clear = ship_combo_queue->entries_14;
        Fn8015519CPair *zero = ship_combo_queue->pairs_90;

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
