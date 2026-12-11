typedef signed short s16;
typedef signed int s32;

typedef struct {
    char pad0[0x14];
    s16 value14;
    char pad16[0x46];
} PartyMemberSetAccessoryEntry;

extern PartyMemberSetAccessoryEntry game_progress[];
extern void party_refresh_summary(void);

/*
 * Stores equipment id `value` in slot +0x14 (accessory, per status_panel_fill_member_record) of
 * member record `index`, then recomputes the party summary (party_refresh_summary).
 */
#pragma peephole off
void party_member_set_accessory(s32 index, s16 value) {
    game_progress[index].value14 = value;
    party_refresh_summary();
}
#pragma peephole reset
