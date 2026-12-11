typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipSkillCollectLearnedSortedEntry {
    u8 index_00;
    u8 pad_01;
    s16 value_02;
} ShipSkillCollectLearnedSortedEntry;

typedef struct ShipSkillCollectLearnedSortedSkill {
    u8 pad_00[0x11];
    s8 kind_11;
    s16 cost_12;
    u8 pad_14[0x1C];
} ShipSkillCollectLearnedSortedSkill;

extern ShipSkillCollectLearnedSortedSkill magic_records[];

extern s32 ship_skill_compare_cost(const void *left, const void *right);
extern void game_qsort(void *base, u32 count, u32 size, s32 (*compare)(const void *, const void *));

s32 ship_skill_collect_learned_sorted(u8 *out, s8 *mask, s32 kind)
{
    ShipSkillCollectLearnedSortedEntry list[6];
    ShipSkillCollectLearnedSortedEntry *entry;
    s32 count;
    s32 i;
    s32 found;
    ShipSkillCollectLearnedSortedSkill *skill;

    count = 0;
    skill = magic_records;
    if (out != 0 && mask != 0) {
        entry = list;
        for (i = 0, found = 0; i < 0x24 && found < 6; i++) {
            if ((mask[0xF + i / 8] & (1 << (i % 8))) != 0 && kind == skill[i].kind_11) {
                entry->index_00 = i;
                found++;
                entry->value_02 = skill[i].cost_12;
                entry++;
            }
        }
        count = found;
        for (; found < 6; found++) {
            list[found].index_00 = 0x24;
            list[found].value_02 = 0x2710;
        }
        game_qsort(list, 6, 4, ship_skill_compare_cost);
        out[0] = list[0].index_00;
        out[1] = list[1].index_00;
        out[2] = list[2].index_00;
        out[3] = list[3].index_00;
        out[4] = list[4].index_00;
        out[5] = list[5].index_00;
    }
    return count;
}
