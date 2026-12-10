typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

extern s8 game_progress[];
extern u8 item_records[];

/* Party member record: 0x5C bytes, eight records at the start of game_progress. */
typedef struct Member {
    u8 pad_00[0x0D];
    s8 mp_0D;
    s8 max_mp_0E;
    u8 pad_0F[0x09];
    s16 hp_18;
    s16 max_hp_1A;
    u8 pad_1C[0x0C];
    f32 max_mp_28;
    u8 pad_2C[0x0E];
    s16 stats_3A[5];
    u8 pad_44[0x18];
} Member;

/* Item effect row: 0x24 bytes, indexed from item id 0xF0 in item_records. */
typedef struct ItemRow {
    u8 pad_00[0x12];
    s8 restore_kind_12;
    u8 target_mode_13;
    s8 bonus_chance_14;
    u8 pad_15[0x07];
    s16 amount_1C;
    u8 pad_1E[0x06];
} ItemRow;

extern void party_refresh_summary(void);
extern void cupil_change_form(s32 arg0);
extern void inventory_add_to_list(s16 value, s32 mode);
extern void inventory_take_category0(s16 value);
extern void inventory_add_category0(s16 value);
extern s32 game_rand(void);
extern void inventory_take_item(s16 value);

/* After an item effect: for item ids 0xF0..0x13F, roll the row's bonus chance
 * (percent) and on success run inventory_take_item for the item.  `chance` is an s8
 * helper local: retail keeps it in r28 in every case, including case 76. */
static inline void roll_bonus(s32 value)
{
    s8 chance;
    s32 roll;

    if ((s16)value >= 0xF0) {
        if ((s16)value < 0x140) {
            chance = *(item_records + ((s16)value - 0xF0) * 0x24 + 0x14);
            if (chance != 0) {
                roll = game_rand();
                roll %= 100;
                if (chance > roll) {
                    inventory_take_item((s16)value);
                }
            }
        }
    }
}

static inline void restore_hp(Member* member, ItemRow* row)
{
    switch (row->restore_kind_12) {
    case 31:
    case 50:
        member->hp_18 += row->amount_1C;
        if (member->hp_18 > member->max_hp_1A) {
            member->hp_18 = member->max_hp_1A;
        }
        break;
    case 32:
    case 51:
        member->hp_18 = member->max_hp_1A;
        break;
    }
}

static inline void restore_sp(Member* member, ItemRow* row)
{
    switch (row->restore_kind_12) {
    case 48:
    case 50:
        member->mp_0D += row->amount_1C;
        if (member->mp_0D > member->max_mp_0E) {
            member->mp_0D = member->max_mp_0E;
        }
        break;
    case 49:
    case 51:
        member->mp_0D = member->max_mp_0E;
        break;
    }
}

/* Apply the field effect of battle/field item `value` (kind = its row's
 * restore_kind_12) to party member `index` or, when the row's target mode is
 * not 1, to every occupied party slot. Returns 0 for unsupported kinds. */
s32 party_member_record(s32 index, s32 value, u8 kind)
{
    s32 i;
    s32 count;
    s32 member;
    ItemRow* row;
    Member* target;
    s32 mode;

    row = (ItemRow*)item_records + (value - 0xF0);
    target = (Member*)game_progress + index;
    mode = row->target_mode_13;

    switch ((s8)kind) {
    case 31:
    case 32:
        if (mode == 1) {
            restore_hp(target, row);
        } else {
            for (i = 0; i < 4; i++) {
                member = game_progress[0x328 + i];
                if (member != -1) {
                    restore_hp((Member*)game_progress + member, row);
                }
            }
        }
        roll_bonus(value);
        break;
    case 48:
    case 49:
        if (mode == 1) {
            restore_sp(target, row);
        } else {
            for (i = 0; i < 4; i++) {
                member = game_progress[0x328 + i];
                if (member != -1) {
                    restore_sp((Member*)game_progress + member, row);
                }
            }
        }
        roll_bonus(value);
        break;
    case 50:
    case 51:
        if (mode == 1) {
            restore_hp(target, row);
            restore_sp(target, row);
        } else {
            for (i = 0; i < 4; i++) {
                member = game_progress[0x328 + i];
                if (member != -1) {
                    restore_hp((Member*)game_progress + member, row);
                    restore_sp((Member*)game_progress + member, row);
                }
            }
        }
        roll_bonus(value);
        break;
    case 54:
        target->stats_3A[0] += row->amount_1C;
        if (target->stats_3A[0] > 999) {
            target->stats_3A[0] = 999;
        }
        roll_bonus(value);
        break;
    case 55:
        target->stats_3A[1] += row->amount_1C;
        if (target->stats_3A[1] > 999) {
            target->stats_3A[1] = 999;
        }
        roll_bonus(value);
        break;
    case 56:
        target->stats_3A[2] += row->amount_1C;
        if (target->stats_3A[2] > 999) {
            target->stats_3A[2] = 999;
        }
        roll_bonus(value);
        break;
    case 57:
        target->stats_3A[3] += row->amount_1C;
        if (target->stats_3A[3] > 999) {
            target->stats_3A[3] = 999;
        }
        roll_bonus(value);
        break;
    case 58:
        target->stats_3A[4] += row->amount_1C;
        if (target->stats_3A[4] > 999) {
            target->stats_3A[4] = 999;
        }
        roll_bonus(value);
        break;
    case 59:
        target->max_hp_1A += row->amount_1C;
        if (target->max_hp_1A > 9999) {
            target->max_hp_1A = 9999;
        }
        roll_bonus(value);
        break;
    case 60:
        target->max_mp_0E += row->amount_1C;
        target->max_mp_28 += row->amount_1C;
        if (target->max_mp_0E > 99) {
            target->max_mp_0E = 99;
            target->max_mp_28 = 99.0f;
        }
        roll_bonus(value);
        break;
    case 53:
        game_progress[0x330]++;
        roll_bonus(value);
        cupil_change_form(0x103);
        game_progress[0xB4C] = 1;
        break;
    case 75:
        game_progress[0x32F]++;
        roll_bonus(value);
        cupil_change_form(0x121);
        game_progress[0xB4C] = 2;
        break;
    case 76:
        count = game_progress[0x330];
        for (i = 0; i < count; i++) {
            inventory_add_to_list(0x103, 3);
        }
        count = game_progress[0x32F];
        for (i = 0; i < count; i++) {
            inventory_add_to_list(0x121, 3);
        }
        game_progress[0x330] = 0;
        game_progress[0x32F] = 0;
        game_progress[0x32E] = 0x20;
        inventory_take_category0(*(s16*)(game_progress + 0xC8));
        inventory_add_category0(0x20);
        *(s16*)(game_progress + 0xC8) = 0x20;
        game_progress[0xB4C] = 3;
        roll_bonus(value);
        break;
    default:
        return 0;
    }

    party_refresh_summary();
    return 1;
}
