typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct RewardItem {
    s16 id;
    s8 count;
    u8 pad_03;
} RewardItem;

typedef struct RewardMember {
    s8 id;
    u8 active;
    u8 pad_02;
    u8 level;
    s32 experience;
    s32 reference;
    u8 pad_0C[0x20];
    s16 stats[9];
    u8 pad_3E[6];
} RewardMember;

typedef struct RewardResult {
    s32 experience;
    s32 unused;
    s32 money;
    RewardItem items[3];
    s16 mode;
    u8 pad_1A[2];
    void *experience_table;
    RewardMember members[4];
} RewardResult;

typedef struct RewardDrop {
    s16 id;
    s16 count;
} RewardDrop;

typedef struct RewardState {
    u8 pad_00[4];
    s16 mode;
    RewardDrop drops[4];
    u8 pad_16[2];
    s32 experience;
    s32 money;
} RewardState;

typedef struct PartyMember {
    u8 pad_00[0x0B];
    u8 level;
    u8 pad_0C[2];
    s8 stat_0E;
    u8 pad_0F[0x0B];
    s16 stat_1A;
    s16 stat_1C;
    s16 stat_1E;
    u8 pad_20[4];
    s32 experience;
    u8 pad_28[0x12];
    s16 stat_3A;
    s16 stat_3C;
    s16 stat_3E;
    s16 stat_40;
    s16 stat_42;
    u8 pad_44[0x18];
} PartyMember;

extern RewardResult battle_result;
extern RewardState *ship_battle_table;
extern void *growth_tables;
extern u8 game_progress[];
extern u8 party_derived_stats[];

extern u8 *ship_party_record(void);
extern void ship_summary_write_back_party(void);
extern void party_refresh_summary(void);
extern void *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *object);
extern void words_copy_block(void *destination, const void *source, s32 length);
extern void party_member_set_experience(s32 member, u32 value);
extern void inventory_add_item(s16 value);

static inline void reset_items(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        battle_result.items[i].id = -1;
        battle_result.items[i].count = 0;
    }
}

static inline void copy_saved(u8 *saved)
{
    words_copy_block(game_progress + 0x714, saved + 0xE, 0x140);
    words_copy_block(game_progress + 0x994, saved + 0x14E, 0x78);
}

static inline void grant_items(void)
{
    s16 id;
    s32 i;
    s32 j;
    s8 *count;

    for (i = 0; i < 3; i++) {
        id = battle_result.items[i].id;
        if (id != -1) {
            count = &battle_result.items[i].count;
            for (j = 0; j < *count; j++) {
                inventory_add_item(id);
            }
        }
    }
}

void ship_battle_apply_result(void)
{
    u8 *saved;
    s32 count;
    s32 k;

    saved = ship_party_record();
    switch (ship_battle_table->mode) {
    case 1: {
        s16 drop_id;
        s32 i;
        s32 gain;
        PartyMember *member;
        RewardMember *out;
        RewardMember *before;
        s32 j;
        s32 money;

        count = 0;
        for (k = 0; k < 4; k++) {
            battle_result.members[k].id = -1;
            if ((s8)saved[k] != -1) {
                count++;
            }
        }
        gain = ship_battle_table->experience / count + 1;
        battle_result.experience = gain;
        battle_result.unused = 0;
        money = ship_battle_table->money;
        battle_result.money = money;
        *(s32 *)(game_progress + 0x34C) += money;
        reset_items();
        for (k = 0; k < 4; k++) {
            drop_id = ship_battle_table->drops[k].id;

            if (drop_id != -1) {
                for (j = 0; j < 3; j++) {
                    if (battle_result.items[j].id == drop_id) {
                        battle_result.items[j].count += ship_battle_table->drops[k].count;
                        j = 10;
                        break;
                    }
                }
                if (j != 10) {
                    for (j = 0; j < 3; j++) {
                        if (battle_result.items[j].id == -1) {
                            battle_result.items[j].id = drop_id;
                            battle_result.items[j].count = ship_battle_table->drops[k].count;
                            break;
                        }
                    }
                }
            }
        }
        battle_result.mode = 2;
        battle_result.experience_table = growth_tables;
        before = arena_allocate_tracked(sizeof(battle_result.members));
        ship_summary_write_back_party();
        for (i = 0; i < 4; i++) {
            s32 id = *(s8 *)(game_progress + 0x328 + i);

            if (id == -1) {
                break;
            }
            member = (PartyMember *)(game_progress + id * 0x5C);
            out = &battle_result.members[i];
            out->id = id;
            out->active = 1;
            out->level = member->level;
            out->experience = member->experience;
            out->reference = *(s32 *)(party_derived_stats + id * 0x78 + 0x18);
            before[i].stats[0] = member->stat_3A;
            before[i].stats[1] = member->stat_3C;
            before[i].stats[2] = member->stat_3E;
            before[i].stats[3] = member->stat_40;
            before[i].stats[4] = member->stat_42;
            before[i].stats[5] = member->stat_1A;
            before[i].stats[8] = member->stat_0E;
            before[i].stats[7] = member->stat_1E;
            before[i].stats[6] = member->stat_1C;
            party_member_set_experience(id, member->experience + gain);
            out->stats[0] = member->stat_3A - before[i].stats[0];
            out->stats[1] = member->stat_3C - before[i].stats[1];
            out->stats[2] = member->stat_3E - before[i].stats[2];
            out->stats[3] = member->stat_40 - before[i].stats[3];
            out->stats[4] = member->stat_42 - before[i].stats[4];
            out->stats[5] = member->stat_1A - before[i].stats[5];
            out->stats[8] = member->stat_0E - before[i].stats[8];
            out->stats[7] = member->stat_1E - before[i].stats[7];
            out->stats[6] = member->stat_1C - before[i].stats[6];
        }
        arena_free_list0_clone(before);
        party_refresh_summary();
        copy_saved(saved);
        grant_items();
        break;
    }
    case 3:
    case 4:
        break;
    default: {
        s32 i;

        count = 0;
        for (k = 0; k < 4; k++) {
            battle_result.members[k].id = -1;
            if ((s8)saved[k] != -1) {
                count++;
            }
        }
        battle_result.experience = 0;
        battle_result.unused = 0;
        battle_result.money = 0;
        reset_items();
        battle_result.mode = 2;
        battle_result.experience_table = growth_tables;
        ship_summary_write_back_party();
        for (i = 0; i < 4; i++) {
            s32 id = *(s8 *)(game_progress + 0x328 + i);
            PartyMember *member;
            RewardMember *out;

            if (id == -1) {
                break;
            }
            member = (PartyMember *)(game_progress + id * 0x5C);
            out = &battle_result.members[i];
            out->id = id;
            out->active = 1;
            out->level = member->level;
            out->experience = member->experience;
            out->reference = *(s32 *)(party_derived_stats + id * 0x78 + 0x18);
            out->level = member->level;
            out->stats[0] = 0;
            out->stats[1] = 0;
            out->stats[2] = 0;
            out->stats[3] = 0;
            out->stats[4] = 0;
            out->stats[5] = 0;
            out->stats[8] = 0;
            out->stats[7] = 0;
            out->stats[6] = 0;
        }
        copy_saved(saved);
        break;
    }
    }
    arena_free_list0_clone(ship_battle_table);
}
