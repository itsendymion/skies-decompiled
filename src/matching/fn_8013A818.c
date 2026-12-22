typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipPartyMemberShowNameMember {
    char pad_00[0x04];
    s8 slot_04;
} ShipPartyMemberShowNameMember;

typedef struct ShipPartyMemberShowNameRow {
    char pad_00[0x12];
    s16 id_12;
    char pad_14[0x0E];
} ShipPartyMemberShowNameRow;

extern char *ship_part_descriptions[];
extern char ship_blank_name_text[2];

extern u8 *ship_party_record(void);
extern void ship_name_caption_set_side(s8 flag);
extern void ship_name_caption_set_text(char *text);

void ship_party_member_show_name(ShipPartyMemberShowNameMember *member)
{
    ShipPartyMemberShowNameRow *rows;
    s32 flag;
    s32 slot;
    char *text = 0;
    u8 *stats;
    s32 found;
    s32 index;

    rows = (ShipPartyMemberShowNameRow *)(ship_party_record() + 0x298);
    if (member != 0 && rows != 0) {
        slot = member->slot_04;
        flag = slot >= 3;
        stats = ship_party_record() + 0x238;
        found = 0;
        if (stats != 0 && slot >= 0 && slot < 5 && (s8)stats[slot * 0x22 + 0x74] >= 0) {
            found = 1;
        }
        if (found != 0) {
            index = rows[member->slot_04].id_12 - 0x190;
            text = ship_part_descriptions[index];
        }
        if (text == 0) {
            text = ship_blank_name_text;
        }
        ship_name_caption_set_side(flag);
        ship_name_caption_set_text(text);
    }
}
