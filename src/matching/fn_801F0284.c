typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

typedef struct PartyUseFromMenuRow {
    char pad_00[0x12];
    u8 kind_12;
    char pad_13[0x11];
} PartyUseFromMenuRow;

extern s8 game_progress[];
extern const PartyUseFromMenuRow item_records[];
extern const PartyUseFromMenuRow ship_item_records[];

extern void party_member_apply_item_restore(s32 slot, s32 member, s32 value);
extern void party_member_record(s32 first, s32 value, s32 kind);
extern s32 ship_item_apply_effect(s32 value, s32 kind);

s32 party_use_from_menu(s32 slot, s32 first, s32 kind, s32 value, s32 all)
{
    s8 *member;
    s32 i;
    s32 index;
    const PartyUseFromMenuRow *row;
    s32 id;

    switch (kind) {
    case 0:
        member = game_progress + slot * 0x5C;
        member[0xD]--;
        if (all == 1) {
            party_member_apply_item_restore(slot, first, value);
        } else {
            for (i = 0; i < 4; i++) {
                id = game_progress[0x328 + i];
                if (id != -1) {
                    party_member_apply_item_restore(slot, id, value);
                }
            }
        }
        break;
    case 1:
        index = value - 0xF0;
        row = item_records + index;
        party_member_record(first, value, row->kind_12);
        break;
    case 5:
        index = value - 0x1E0;
        row = ship_item_records + index;
        ship_item_apply_effect(value, row->kind_12);
        break;
    }
    return 1;
}
