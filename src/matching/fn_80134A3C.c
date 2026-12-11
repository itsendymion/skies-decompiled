typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipRecordInitFromTemplatePart {
    u8 raw_00[0x12];
    s16 level_12;
    s8 kind_14;
    s8 slot_15;
    s16 hp_16;
    s16 mp_18;
    s16 attack_1A;
    s16 defense_1C;
    s8 flag_1E;
    s8 flag_1F;
    s8 flag_20;
    u8 pad_21;
} ShipRecordInitFromTemplatePart;

typedef struct ShipRecordInitFromTemplateCard {
    u8 raw_00[0x11];
    s8 id_11;
    u8 pad_12[2];
    s32 max_hp_14;
    s32 current_hp_18;
    s16 mp_1C;
    s16 mpBonus_1E;
    s16 attack_20;
    s16 attackBonus_22;
    s16 defense_24;
    s16 defenseBonus_26;
    s16 stat_28;
    s16 stat_2A;
    s16 stat_2C;
    s16 stat_2E;
    s16 stat_30;
    s16 stat_32;
    s16 bonus_34[6];
    s16 speed_40;
    s16 speedBonus_42;
    s16 luck_44;
    s16 luckBonus_46;
    s16 will_48;
    s16 extra_4A[7];
    s32 exp_58;
    s32 next_5C;
    ShipRecordInitFromTemplatePart parts_60[5];
} ShipRecordInitFromTemplateCard;

typedef struct ShipRecordInitFromTemplateSourcePart {
    u8 raw_00[0x0A];
} ShipRecordInitFromTemplateSourcePart;

typedef struct ShipRecordInitFromTemplateSource {
    u8 raw_00[0x14];
    s32 hp_14;
    s16 luck_18;
    s16 mp_1A;
    s16 attack_1C;
    s16 defense_1E;
    s16 will_20;
    s16 speed_22;
    s16 stat_24;
    s16 stat_26;
    s16 stat_28;
    s16 stat_2A;
    s16 stat_2C;
    s16 stat_2E;
    ShipRecordInitFromTemplateSourcePart parts_30[4];
    u8 pad_58[0x20];
} ShipRecordInitFromTemplateSource;

typedef struct ShipRecordInitFromTemplateTable {
    const u8 *entries_00[4];
} ShipRecordInitFromTemplateTable;

/* Ship template table (.rodata; const as in accepted ship_apply_slot_score). */
extern const ShipRecordInitFromTemplateSource ship_templates[];
extern ShipRecordInitFromTemplateTable ship_record_part_tables[];

extern s32 ship_stats_table_id_valid(s32 id);
extern void *words_copy_block(void *destination, const void *source, u32 size);
extern void ship_descriptor_init(ShipRecordInitFromTemplatePart *part, const ShipRecordInitFromTemplateSourcePart *source, const u8 *text);
extern void *memset(void *destination, int value, u32 size);

static inline void clear_part(ShipRecordInitFromTemplatePart *part)
{
    if (part != 0) {
        memset(part, 0, 0x11);
        part->level_12 = -1;
        part->kind_14 = -1;
        part->slot_15 = -1;
        part->hp_16 = 0;
        part->mp_18 = 0;
        part->attack_1A = 0;
        part->defense_1C = 0;
        part->flag_1E = 0;
        part->flag_1F = 0;
        part->flag_20 = 0;
    }
}

static inline void init_parts(ShipRecordInitFromTemplatePart *parts, const ShipRecordInitFromTemplateSourcePart *sources, const u8 **entries)
{
    s32 i;

    if (parts == 0 || sources == 0 || entries == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        ship_descriptor_init(&parts[i], &sources[i], entries[i]);
    }
    for (; i < 5; i++) {
        clear_part(&parts[i]);
    }
}

/* Initialize a ship card from its template, then its four named parts and
 * one empty part. Maximum and current HP both begin at the template value. */
void ship_record_init_from_template(ShipRecordInitFromTemplateCard *card, s32 id)
{
    const ShipRecordInitFromTemplateSource *source;
    s32 value;

    if (card == 0 || ship_stats_table_id_valid(id) == 0) {
        return;
    }
    source = &ship_templates[id];
    words_copy_block(card, source, 0x11);
    card->id_11 = id;
    card->max_hp_14 = source->hp_14;
    /* Matching-only read view preserves both retail HP loads at 80134A94/80134A9C. */
    card->current_hp_18 = ((ShipRecordInitFromTemplateSource *)source)->hp_14;
    card->mp_1C = source->mp_1A;
    card->mpBonus_1E = 0;
    card->attack_20 = source->attack_1C;
    card->attackBonus_22 = 0;
    card->defense_24 = source->defense_1E;
    card->defenseBonus_26 = 0;
    value = source->stat_24;
    card->stat_28 = value;
    card->bonus_34[0] = 0;
    value = source->stat_26;
    card->stat_2A = value;
    card->bonus_34[1] = 0;
    value = source->stat_28;
    card->stat_2C = value;
    card->bonus_34[2] = 0;
    value = source->stat_2A;
    card->stat_2E = value;
    card->bonus_34[3] = 0;
    value = source->stat_2C;
    card->stat_30 = value;
    card->bonus_34[4] = 0;
    value = source->stat_2E;
    card->stat_32 = value;
    card->bonus_34[5] = 0;
    card->speed_40 = source->speed_22;
    card->speedBonus_42 = 0;
    card->luck_44 = source->luck_18;
    card->luckBonus_46 = 0;
    card->will_48 = source->will_20;
    card->extra_4A[0] = 0;
    card->extra_4A[1] = 0;
    card->extra_4A[2] = 0;
    card->extra_4A[3] = 0;
    card->extra_4A[4] = 0;
    card->extra_4A[5] = 0;
    card->extra_4A[6] = 0;
    card->exp_58 = 0;
    card->next_5C = 0;
    init_parts(card->parts_60, source->parts_30, ship_record_part_tables[id].entries_00);
}
