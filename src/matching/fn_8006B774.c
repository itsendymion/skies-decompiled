typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleStageLightsStartListSlot {
    void *field_00;
    void *field_04;
    void *field_08;
    u8 field_0C;
    char pad_0D[3];
} BattleStageLightsStartListSlot;

typedef struct BattleStageLightsStartListEntry {
    s8 field_00;
    char pad_01;
    s16 field_02;
    char pad_04[4];
    s16 field_08;
    char pad_0A[0x5A];
    void *field_64;
} BattleStageLightsStartListEntry;

extern BattleStageLightsStartListSlot battle_light_registry[];

s32 battle_stage_light_start_task(s32 arg0, void **out, BattleStageLightsStartListEntry *entry, void *arg3);

/* Walks up to 32 0x68-byte entries (terminated by a negative kind byte),
   creating a descriptor with battle_stage_light_start_task for each entry whose registry slot
   (+0x08) is free and recording it there. Returns the entries examined. */
s32 battle_stage_lights_start_list(BattleStageLightsStartListEntry *entries) {
    BattleStageLightsStartListEntry *entry;
    s8 index;
    s32 slot_index;
    s32 arg0;
    void *arg3;
    void *found;
    s32 is_available;

    index = 0;
    if (entries != 0) {
        goto has_entries;
    }

    return 0;
    goto loop_test;

loop_body:
    /* Negative kind byte terminates the list. */
    if (entry->field_00 < 0) {
        goto done;
    }

    arg3 = entry->field_64;
    arg0 = entry->field_02;
    /* Always true here: inlined slot-index helper with null default 1. */
    if (entry != 0) {
        slot_index = entry->field_08;
    } else {
        slot_index = 1;
    }

    if ((s16)slot_index >= 4) {
        is_available = 0;
    } else {
        BattleStageLightsStartListSlot *probe_slot;

        probe_slot = &battle_light_registry[(s16)slot_index];
        if (probe_slot->field_0C != 0) {
            is_available = 0;
        } else {
            is_available = 1;
        }
    }

    if (is_available == 0) {
        found = 0;
    } else if (battle_stage_light_start_task(arg0, &found, entry, arg3) != 0) {
        /* Entry copy inside the descriptor payload (descriptor +0x24, +0x28). */
        battle_light_registry[(s16)slot_index].field_00 = (void *)((char *)((void **)found)[9] + 0x28);
        battle_light_registry[(s16)slot_index].field_04 = found;
        battle_light_registry[(s16)slot_index].field_08 = 0;
        battle_light_registry[(s16)slot_index].field_0C = 1;
    }

    entry++;
    index++;

loop_test:
    if (index < 0x20) {
        goto loop_body;
    }

done:
    return index;

has_entries:
    entry = entries;
    goto loop_test;
}
