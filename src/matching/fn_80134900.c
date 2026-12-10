typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Fn80134900Slot {
    char pad_00[0x0B];
    s8 kind_0B;
    char pad_0C[0x02];
    u8 value_0E;
    char pad_0F[0x0D];
} Fn80134900Slot;

typedef struct Fn80134900State {
    char pad_00[0x1C6];
    Fn80134900Slot slots_1C6[4];
    char pad_236[0x02];
    s32 field_238;
    char pad_23C[0x14];
    s32 value_250;
} Fn80134900State;

typedef struct Fn80134900Entry {
    char pad_00[0x0D];
    u8 value_0D;
    char pad_0E[0x4E];
} Fn80134900Entry;

extern Fn80134900State shared_party_record;
extern u8 game_progress[];

extern void ship_summary_restore_lists(Fn80134900State *state);

void ship_summary_write_back_party(void)
{
    Fn80134900State *state = &shared_party_record;
    Fn80134900Slot *slot;
    s8 *record;
    s32 i;

    ship_summary_restore_lists(state);
    if (shared_party_record.slots_1C6 != 0) {
        slot = state->slots_1C6;
        for (i = 0; i < 4; i++, slot++) {
            if (slot != 0 && slot->kind_0B >= 0 && slot->kind_0B < 6) {
                ((Fn80134900Entry *)game_progress)[slot->kind_0B].value_0D = slot->value_0E;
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
