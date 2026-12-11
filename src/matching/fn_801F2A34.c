typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct PartyMemberSetExperienceRecord {
    u8 pad_00[0x0B];
    s8 level_0B;
    u8 pad_0C;
    s8 mp_0D;
    s8 mp_max_0E;
    u8 pad_0F[0x09];
    s16 hp_18;
    s16 hp_max_1A;
    s16 first_1C;
    s16 second_1E;
    u8 pad_20[0x04];
    s32 exp_24;
    f32 mp_growth_28;
    u8 pad_2C[0x0E];
    s16 stats_3A[5];
} PartyMemberSetExperienceRecord;

typedef struct PartyMemberSetExperienceGrowth {
    u8 pad_00[0x1E];
    s16 hp_1E;
    u8 pad_20[0x0C];
    f32 mp_2C;
    u8 pad_30[0x30];
    s16 base_60[5];
    u8 pad_6A[0x02];
    f32 rate_6C[5];
    u8 pad_80[0x18];
} PartyMemberSetExperienceGrowth;

typedef struct PartyMemberSetExperienceState {
    u8 pad_00[0x18];
    s32 next_18;
} PartyMemberSetExperienceState;

typedef struct PartyMemberSetExperienceTable {
    s32 exp_00[0x63];
} PartyMemberSetExperienceTable;

extern u8 game_progress[];
extern u8 party_derived_stats[];
extern PartyMemberSetExperienceTable *growth_tables;
extern PartyMemberSetExperienceGrowth character_records[];
extern s8 level_pairs[][2];

extern const f32 lbl_8034C140;
extern const f32 lbl_8034C144;
extern const f32 lbl_8034C148;
extern const f32 lbl_8034C14C;

extern s32 game_rand(void);

/* Sets a party member's experience and applies every level gained: the five
   stats (capped at 999), MP (s8, capped at 99) and HP (s16, capped at 9999;
   the gain is a quarter of a random share of stat 2 plus the growth table's
   base). Field names follow party_member_record (mp_0D, hp_18). */
s32 party_member_set_experience(s32 member, s32 exp)
{
    s8 (*pair)[2];
    s32 level;
    s32 old;
    s32 k;
    s32 gained;
    PartyMemberSetExperienceState *state;
    PartyMemberSetExperienceRecord *record;
    PartyMemberSetExperienceGrowth *growth;
    s32 *entry;
    f32 target;
    f32 part;
    f32 value;
    f32 chance;
    s16 delta;
    s8 mp;
    s32 gain;

    record = (PartyMemberSetExperienceRecord *)(game_progress + member * 0x5C);
    old = record->exp_24;
    entry = growth_tables[member].exp_00;
    state = (PartyMemberSetExperienceState *)(party_derived_stats + member * 0x78);
    growth = &character_records[member];
    if (exp > 99999999) {
        exp = 99999999;
    }
    record->exp_24 = exp;
    pair = &level_pairs[member * 0x63];
    gained = 0;
    for (level = 0; level < 99; level++, entry++, pair++) {
        if (*entry > exp) {
            break;
        }
        if (*entry > old) {
            gained++;
            for (k = 0; k < 5; k++) {
                target = growth->rate_6C[k];
                target *= (f32)level;
                target += (f32)growth->base_60[k];
                part = target * lbl_8034C140;
                value = target * (lbl_8034C144 * (lbl_8034C148 * (f32)game_rand()));
                value += part;
                delta = (s16)(value - (f32)record->stats_3A[k]);
                if (delta <= 0 || (f32)delta >= lbl_8034C14C * growth->rate_6C[k]) {
                    part = target * lbl_8034C140;
                    value = target * (lbl_8034C144 * (lbl_8034C148 * (f32)game_rand()));
                    value += part;
                }
                if (value < (f32)record->stats_3A[k]) {
                    value = (f32)record->stats_3A[k];
                }
                if (value > 999.0f) {
                    value = 999.0f;
                }
                record->stats_3A[k] = (s16)(s32)value;
            }
            record->mp_growth_28 += growth->mp_2C;
            mp = (s8)(s32)record->mp_growth_28;
            if (mp > 99) {
                mp = 99;
                record->mp_growth_28 = 99.0f;
            }
            record->mp_0D += (s8)(mp - record->mp_max_0E);
            record->mp_max_0E = mp;
            if (record->mp_0D > record->mp_max_0E) {
                record->mp_0D = record->mp_max_0E;
            }
            chance = lbl_8034C148 * (f32)game_rand();
            chance = (f32)record->stats_3A[2] * chance;
            gain = (s32)(chance / 4.0f);
            gain += growth->hp_1E;
            record->hp_max_1A += gain;
            if (record->hp_max_1A > 9999) {
                gain -= record->hp_max_1A - 9999;
                record->hp_max_1A = 9999;
            }
            record->hp_18 += gain;
            record->second_1E = (*pair)[1];
            record->first_1C = (*pair)[0];
        }
    }
    record->level_0B = level;
    if (level <= 99) {
        state->next_18 = -1;
    } else {
        state->next_18 = *entry - exp;
    }
    return gained;
}
