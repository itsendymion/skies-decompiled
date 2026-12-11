typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipSummaryWriteBackPartySlot {
    char pad_00[0x0B];
    s8 kind_0B;
    char pad_0C[0x02];
    u8 value_0E;
    char pad_0F[0x0D];
} ShipSummaryWriteBackPartySlot;

typedef struct ShipSummaryWriteBackPartyState {
    char pad_00[0x1C6];
    ShipSummaryWriteBackPartySlot slots_1C6[4];
    char pad_236[0x02];
    s32 field_238;
    char pad_23C[0x14];
    s32 value_250;
} ShipSummaryWriteBackPartyState;

typedef struct ShipSummaryWriteBackPartyEntry {
    char pad_00[0x0D];
    u8 value_0D;
    char pad_0E[0x4E];
} ShipSummaryWriteBackPartyEntry;

extern ShipSummaryWriteBackPartyState shared_party_record;
extern u8 game_progress[];

extern void ship_summary_restore_lists(ShipSummaryWriteBackPartyState *state);

void ship_summary_write_back_party(void)
{
    ShipSummaryWriteBackPartyState *state = &shared_party_record;
    ShipSummaryWriteBackPartySlot *slot;
    s8 *record;
    s32 i;

    ship_summary_restore_lists(state);
    if (shared_party_record.slots_1C6 != 0) {
        slot = state->slots_1C6;
        for (i = 0; i < 4; i++, slot++) {
            if (slot != 0 && slot->kind_0B >= 0 && slot->kind_0B < 6) {
                ((ShipSummaryWriteBackPartyEntry *)game_progress)[slot->kind_0B].value_0D = slot->value_0E;
            }
        }
    }
    if (&state->field_238 != 0) {
        record = (s8 *)(game_progress + 0x1568);
        if (*record < 0) {
            record = 0;
        }
        if (record != 0) {
            *(s32 *)(record + 0x14) = state->value_250;
        }
    }
}
