typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipPartyShipInitFromConfigPart {
    u8 raw_00[0x22];
} ShipPartyShipInitFromConfigPart;

typedef struct ShipPartyShipInitFromConfigCard {
    u8 raw_00[0x11];
    s8 id_11;
    u8 pad_12[2];
    s32 hp_14;
    s32 hpMax_18;
    s16 mp_1C;
    s16 mpBonus_1E;
    s16 attack_20;
    s16 attackBonus_22;
    s16 defense_24;
    s16 defenseBonus_26;
    s16 stat_28[6];
    s16 bonus_34[6];
    s16 speed_40;
    s16 speedBonus_42;
    s16 luck_44;
    s16 luckBonus_46;
    s16 extra_48[8];
    u32 flags_58;
    s32 next_5C;
    ShipPartyShipInitFromConfigPart parts_60[5];
} ShipPartyShipInitFromConfigCard;

typedef struct ShipPartyShipInitFromConfigGame {
    u8 pad_00[0x1568];
    s8 state_1568[0x138];
} ShipPartyShipInitFromConfigGame;

extern ShipPartyShipInitFromConfigGame game_progress;

extern void ship_stats_active_selectors(s8 *selectors);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern s32 ship_stats_maximum_hp(s8 *state, s8 *selectors);
extern s32 ship_stats_value_bonus_kind2(s8 *state, s8 *selectors);
extern s32 ship_stats_value_bonus_kind3(s8 *state, s8 *selectors);
extern s32 ship_stats_value_bonus_kind4(s8 *state, s8 *selectors);
extern s32 ship_stats_channel_value(s8 *state, s8 *selectors, s32 index);
extern s32 ship_stats_value_bonus_kind6(s8 *state, s8 *selectors);
extern s32 ship_stats_reserved_zero(s8 *state, s8 *selectors);
extern void ship_weapon_info_fill(ShipPartyShipInitFromConfigPart *part, s8 *state, s8 *selectors, s32 index);
extern s32 ship_stats_selector_id_valid(s32 value);

static inline void initialize_base_stats(ShipPartyShipInitFromConfigCard *card, s8 *state, s8 *selectors)
{
    words_copy_block(card, state + 2, 0x11);
    card->id_11 = state[0];
    card->hp_14 = ship_stats_maximum_hp(state, selectors);
    card->hpMax_18 = *(s32 *)(state + 0x14);
    card->mp_1C = ship_stats_value_bonus_kind2(state, selectors);
    card->mpBonus_1E = 0;
    card->attack_20 = ship_stats_value_bonus_kind3(state, selectors);
    card->attackBonus_22 = 0;
    card->defense_24 = ship_stats_value_bonus_kind4(state, selectors);
    card->defenseBonus_26 = 0;
}

static inline void initialize_remaining_fields(ShipPartyShipInitFromConfigCard *card, s8 *state, s8 *selectors)
{
    s8 *sel;
    ShipPartyShipInitFromConfigPart *part;
    s32 n;
    u32 bit;
    s32 value;
    s32 k;

    card->speed_40 = ship_stats_value_bonus_kind6(state, selectors);
    card->speedBonus_42 = 0;
    card->luck_44 = ship_stats_reserved_zero(state, selectors);
    card->extra_48[7] = card->extra_48[6] = card->extra_48[5] =
        card->extra_48[4] = card->extra_48[3] = card->extra_48[2] =
        card->extra_48[1] = card->extra_48[0] = card->luckBonus_46 = k = 0;
    if (card->parts_60 != 0 && state != 0 && selectors != 0) {
        part = card->parts_60;
        for (k = 0; k < 5; k++, part++) {
            ship_weapon_info_fill(part, state, selectors, k);
        }
    }
    if (&card->flags_58 != 0 && selectors != 0) {
        card->flags_58 = n = 0;
        bit = 1;
        sel = selectors;
        for (; n < 0x16; n++, sel++) {
            value = *sel;
            if (ship_stats_selector_id_valid(value) != 0) {
                card->flags_58 |= bit << value;
            }
        }
    }
    card->next_5C = 0;
}

void ship_party_ship_init_from_config(ShipPartyShipInitFromConfigCard *card)
{
    s32 i;
    u8 *cursor;
    /* Retail reserves this buffer; ship_stats_active_selectors fills 22 selector bytes. */
    s8 selectors[0x20];
    s8 *state;

    if (card == 0) {
        return;
    }
    state = (s8 *)&game_progress + 0x1568;
    if (state[0] < 0) {
        state = 0;
    }
    if (state == 0) {
        return;
    }
    ship_stats_active_selectors(selectors);
    initialize_base_stats(card, state, selectors);
    /* Walk corresponding halfwords in the stat (+0x28) and bonus (+0x34)
     * arrays from their common card base. Each iteration advances two bytes. */
    cursor = (u8 *)card;
    for (i = 0; i < 6; i++, cursor += sizeof(s16)) {
        *(s16 *)(cursor + 0x28) = ship_stats_channel_value(state, selectors, i);
        *(s16 *)(cursor + 0x34) = 0;
    }
    initialize_remaining_fields(card, state, selectors);
}
