typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ShopCheckPartyMembersTarget {
    char pad_00[0x34];
    f32 scale_34;
} ShopCheckPartyMembersTarget;

typedef struct ShopCheckPartyMembersMember {
    char pad_00[0x28];
    ShopCheckPartyMembersTarget *target_28;
} ShopCheckPartyMembersMember;

typedef struct ShopCheckPartyMembersParty {
    char pad_00[0x06];
    u16 id_06;
    char pad_08[0x01];
    u8 forced_09;
    char pad_0A[0x01];
    u8 count_0B;
    char pad_0C[0x04];
    u8 flags_10[0x220];
    ShopCheckPartyMembersMember *members_230[1];
} ShopCheckPartyMembersParty;

typedef struct ShopCheckPartyMembersObject {
    char pad_00[0x24];
    ShopCheckPartyMembersParty *party_24;
} ShopCheckPartyMembersObject;

extern const f32 lbl_8034B7F4;
extern const f32 lbl_8034B7F8;

extern s32 shop_row_has_equipped(s16 id, s32 flag);

s32 shop_check_party_members(ShopCheckPartyMembersObject *object)
{
    u32 i;
    u32 hits;
    s32 result = 0;

    for (i = hits = 0; i < object->party_24->count_0B; i++) {
        ShopCheckPartyMembersParty *party = object->party_24;
        s16 id = party->id_06;
        if (shop_row_has_equipped(id, party->flags_10[i]) != 0) {
            object->party_24->members_230[i]->target_28->scale_34 = lbl_8034B7F4;
            hits++;
            if (hits == object->party_24->count_0B) {
                result = 1;
            }
        } else if (object->party_24->forced_09 != 0) {
            object->party_24->members_230[i]->target_28->scale_34 = lbl_8034B7F8;
        } else {
            object->party_24->members_230[i]->target_28->scale_34 = lbl_8034B7F4;
            result = 1;
        }
    }
    return result;
}
