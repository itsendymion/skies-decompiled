typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ShopCheckFourMembersTarget {
    char pad_00[0x34];
    f32 scale_34;
} ShopCheckFourMembersTarget;

typedef struct ShopCheckFourMembersMember {
    char pad_00[0x28];
    ShopCheckFourMembersTarget *target_28;
} ShopCheckFourMembersMember;

typedef struct ShopCheckFourMembersParty {
    char pad_00[0x06];
    u16 id_06;
    char pad_08[0x01];
    u8 forced_09;
    char pad_0A[0x226];
    ShopCheckFourMembersMember *members_230[4];
} ShopCheckFourMembersParty;

typedef struct ShopCheckFourMembersObject {
    char pad_00[0x24];
    ShopCheckFourMembersParty *party_24;
} ShopCheckFourMembersObject;

extern const f32 lbl_8034B7F4;
extern const f32 lbl_8034B7F8;

extern s32 item_category(s16 id);
extern s32 shop_row_has_equipped(s16 id, s32 flag);

s32 shop_check_four_members(ShopCheckFourMembersObject *object)
{
    s32 result = 0;
    u32 hits;
    u32 i;

    switch (item_category(object->party_24->id_06)) {
    case 5:
        hits = 0;
        if (object->party_24->forced_09 != 0) {
            if (shop_row_has_equipped(object->party_24->id_06, 0) != 0) {
                hits++;
            }
            if (shop_row_has_equipped(object->party_24->id_06, 1) != 0) {
                hits++;
            }
            if (shop_row_has_equipped(object->party_24->id_06, 2) != 0) {
                hits++;
            }
            if (shop_row_has_equipped(object->party_24->id_06, 3) != 0) {
                hits++;
            }
            if (hits != 4) {
                goto partial4;
            }
        }
        result = 1;
        object->party_24->members_230[0]->target_28->scale_34 = lbl_8034B7F4;
        object->party_24->members_230[1]->target_28->scale_34 = lbl_8034B7F4;
        object->party_24->members_230[2]->target_28->scale_34 = lbl_8034B7F4;
        object->party_24->members_230[3]->target_28->scale_34 = lbl_8034B7F4;
        break;
    partial4:
        for (i = 0; i < 4; i++) {
            if (shop_row_has_equipped(object->party_24->id_06, (u8)i) != 0) {
                object->party_24->members_230[i]->target_28->scale_34 = lbl_8034B7F4;
            } else {
                object->party_24->members_230[i]->target_28->scale_34 = lbl_8034B7F8;
            }
        }
        break;
    case 6:
        hits = 0;
        if (object->party_24->forced_09 != 0) {
            if (shop_row_has_equipped(object->party_24->id_06, 0) != 0) {
                hits++;
            }
            if (shop_row_has_equipped(object->party_24->id_06, 1) != 0) {
                hits++;
            }
            if (shop_row_has_equipped(object->party_24->id_06, 2) != 0) {
                hits++;
            }
            if (hits != 3) {
                goto partial3;
            }
        }
        result = 1;
        object->party_24->members_230[0]->target_28->scale_34 = lbl_8034B7F4;
        object->party_24->members_230[1]->target_28->scale_34 = lbl_8034B7F4;
        object->party_24->members_230[2]->target_28->scale_34 = lbl_8034B7F4;
        break;
    partial3:
        for (i = 0; i < 3; i++) {
            if (shop_row_has_equipped(object->party_24->id_06, (u8)i) != 0) {
                object->party_24->members_230[i]->target_28->scale_34 = lbl_8034B7F4;
            } else {
                object->party_24->members_230[i]->target_28->scale_34 = lbl_8034B7F8;
            }
        }
        break;
    }
    return result;
}
