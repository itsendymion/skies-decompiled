typedef signed short s16;
typedef signed int s32;

typedef struct {
    char pad0[0x12];
    s16 value12;
    char pad14[0x48];
} PartyMemberSetArmorEntry;

extern PartyMemberSetArmorEntry game_progress[];
extern void party_refresh_summary(void);

/*
 * Stores equipment id `value` in slot +0x12 (armor, per status_panel_fill_member_record) of
 * member record `index`, then recomputes the party summary (party_refresh_summary).
 */
#pragma peephole off
void party_member_set_armor(s32 index, s16 value) {
    game_progress[index].value12 = value;
    party_refresh_summary();
}
#pragma peephole reset
