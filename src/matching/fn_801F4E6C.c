typedef signed short s16;
typedef signed int s32;

typedef struct {
    char pad0[0x10];
    s16 value10;
    char pad12[0x4A];
} PartyMemberSetWeaponEntry;

extern PartyMemberSetWeaponEntry game_progress[];
extern void party_refresh_summary(void);

/*
 * Stores equipment id `value` in slot +0x10 (weapon, per status_panel_fill_member_record) of
 * member record `index`, then recomputes the party summary (party_refresh_summary).
 */
#pragma peephole off
void party_member_set_weapon(s32 index, s16 value) {
    game_progress[index].value10 = value;
    party_refresh_summary();
}
#pragma peephole reset
