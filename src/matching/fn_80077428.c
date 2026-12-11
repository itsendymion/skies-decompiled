#include "battle/encounter_file.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleSetupMembersAndFormationSlot {
    s16 first;
    s16 second;
} BattleSetupMembersAndFormationSlot;

typedef struct BattleSetupMembersAndFormationSetup {
    u8 formation_00;
    u8 group_01;
    u8 value_02;
    u8 value_03;
    u8 event_04;
    u8 event_05;
    s16 value_06;
    s16 value_08;
    s16 value_0A;
    s16 value_0C;
    BattleSetupMembersAndFormationSlot slots_0E[8];
    u32 value_30;
    u32 value_34;
    u8 party_38[0x140];
} BattleSetupMembersAndFormationSetup;

typedef struct BattleSetupMembersAndFormationConfig {
    u8 pad_000[0x2D0];
    s16 value_2D0;
    s16 value_2D2;
    u8 pad_2D4[2];
    s8 formation_2D6;
    u8 value_2D7;
    u8 value_2D8;
} BattleSetupMembersAndFormationConfig;

typedef struct BattleSetupMembersAndFormationParty {
    u8 pad_000[0x328];
    s8 members_328[4];
    u8 pad_32C[0x24];
    u32 value_350;
    u8 pad_354[0x3C0];
    u8 party_714[0x140];
} BattleSetupMembersAndFormationParty;

typedef struct BattleSetupMembersAndFormationStage {
    s16 number_00;
    s16 variant_02;
    u8 pad_04[0xC];
} BattleSetupMembersAndFormationStage;

typedef struct BattleSetupMembersAndFormationMember {
    u8 pad_00[0x1C];
    u32 flags_1C;
} BattleSetupMembersAndFormationMember;

typedef struct BattleSetupMembersAndFormationBuffer {
    s8 formation_00;
    u8 group_01;
    BattleEncounterSlot entries_02[12];
} BattleSetupMembersAndFormationBuffer;

typedef struct Fn800770B8Config Fn80077428EnemyData;

extern s16 battle_slot_characters[12];
extern BattleSetupMembersAndFormationMember *battle_members[12];
extern BattleSetupMembersAndFormationSetup *party_spirit;
extern BattleSetupMembersAndFormationBuffer *battle_formation;
extern s16 battle_enemy_kinds_loaded[4];
extern BattleSetupMembersAndFormationConfig party_derived_stats;
extern BattleSetupMembersAndFormationParty game_progress;
extern BattleSetupMembersAndFormationStage battle_setup;
extern BattleEventFile *battle_event_file;
extern BattleSceneFile *battle_encounter_file;
extern BattleFormation *battle_event_formation;
extern s32 debug_battle_mode;
extern s32 battle_bank_is_boss;
extern void *encounter_data;

extern void *arena_allocate_tracked(u32 size);
extern void *arena_allocate_counted_flagged_list0(s32 heap, u32 size);
extern void words_copy_block(void *destination, void *source, u32 size);
extern void block_fill_bytes(void *destination, s32 value, u32 size);
extern void block_copy_bytes(void *destination, void *source, u32 size);
extern void battle_member_init_party(s8 kind, BattleSetupMembersAndFormationMember *member);
extern s32 battle_slot_is_able(s8 index);
extern void battle_helper_task_spawn(s32 mode);
extern void *file_load_whole(const char *path);
extern s32 file_exists_on_disc(char *path);
extern s32 fn_8025CB24(char *destination, const char *format, ...);
extern Fn80077428EnemyData *battle_enemy_config_lookup(u8 index);
extern void battle_member_init_enemy(BattleSetupMembersAndFormationMember *member, Fn80077428EnemyData *config);

/* Shared with battle_enemy_config_lookup. The final format and seven alignment bytes
 * occupy the last 0x20 bytes of the retail string pool. */
static const char battle_event_path[] = "/battle/epevent.evp";
static const char boss_init_pattern[] = "../battle/ebinit%03d.dat";
static const char enemy_init_fallback[] = "../battle/ecinit000.dat";
static const char enemy_init_pattern[0x20] = "../battle/ecinit%03d.dat";

static inline s32 fn_80077428_leader_present(BattleSetupMembersAndFormationMember **member)
{
    s32 i;

    for (i = 0; i <= 3; i++) {
        if (battle_slot_is_able(i) != 0 && (member[i]->flags_1C & 0x10000) != 0) {
            return 1;
        }
    }
    return 0;
}

static inline void fn_80077428_init_leader_values(void)
{
    if (fn_80077428_leader_present(battle_members) != 0) {
        party_spirit->value_08 = 0;
        party_spirit->value_0A = 0;
    } else {
        party_spirit->value_08 = party_derived_stats.value_2D2;
        party_spirit->value_0A = party_derived_stats.value_2D2;
    }
}

static inline Fn80077428EnemyData *fn_80077428_load_enemy(s32 enemy)
{
    char path[40];
    s32 file;

    if (enemy >= 0x80) {
        file = enemy - 0x80;
        fn_8025CB24(path, boss_init_pattern, file);
        if (file_exists_on_disc(path) == 0) {
            fn_8025CB24(path, enemy_init_fallback, file);
        }
        return file_load_whole(path);
    }
    fn_8025CB24(path, enemy_init_pattern, enemy);
    if (file_exists_on_disc(path) == 0) {
        fn_8025CB24(path, enemy_init_fallback, enemy);
    }
    return file_load_whole(path);
}

void battle_setup_members_and_formation(void)
{
    s32 i;
    s32 stage;
    s8 *source;
    s32 kind;
    BattleFormation *formation;
    Fn80077428EnemyData *configs[4];
    s32 enemy;
    s16 *known;
    BattleSetupMembersAndFormationMember *object;
    s8 formation_id;
    s32 slot;

    i = 0;
    do {
        battle_slot_characters[i] = -1;
        i++;
    } while (i < 12);

    party_spirit = arena_allocate_tracked(0x178);
    party_spirit->value_06 = party_derived_stats.value_2D0;
    i = 0;
    do {
        party_spirit->slots_0E[i].first = -1;
        party_spirit->slots_0E[i].second = -1;
        i++;
    } while (i < 8);
    party_spirit->value_30 = 0;
    party_spirit->value_34 = 0;
    party_spirit->value_0C = game_progress.value_350;
    words_copy_block(party_spirit->party_38, game_progress.party_714, 0x140);
    battle_formation = arena_allocate_tracked(0x26);
    block_fill_bytes(battle_formation, 0xFF, 0x26);

    source = game_progress.members_328;
    for (i = 0; i <= 3; i++) {
        kind = *source++;
        if (kind != -1) {
            object = arena_allocate_counted_flagged_list0(1, 0x114);
            battle_members[i] = object;
            battle_member_init_party(kind, object);
            battle_formation->entries_02[i].kind_00 = kind;
        } else {
            battle_members[i] = 0;
        }
        battle_slot_characters[i] = kind;
    }

    fn_80077428_init_leader_values();
    party_spirit->event_05 = 0;
    party_spirit->event_04 = 0;

    stage = battle_setup.number_00;
    if (stage != -1) {
        switch (stage) {
        case 0x2D:
            switch (game_progress.members_328[3]) {
            case 3:
                break;
            case 4:
                stage = 0x2E;
                break;
            case 5:
                stage = 0x2F;
                break;
            }
            break;
        case 0x1D:
            switch (game_progress.members_328[3]) {
            case 3:
                break;
            case 4:
                stage = 0x30;
                break;
            case 5:
                stage = 0x33;
                break;
            }
            break;
        case 0x1E:
            switch (game_progress.members_328[3]) {
            case 3:
                break;
            case 4:
                stage = 0x31;
                break;
            case 5:
                battle_setup.number_00 = 0x33;
                stage = 0x34;
                break;
            }
            break;
        case 0x1F:
            switch (game_progress.members_328[3]) {
            case 3:
                break;
            case 4:
                stage = 0x32;
                break;
            case 5:
                stage = 0x35;
                break;
            }
            break;
        case 0x45:
            switch (game_progress.members_328[3]) {
            case 3:
                break;
            case 4:
                stage = 0x46;
                break;
            case 5:
                stage = 0x47;
                break;
            }
            break;
        }
        battle_setup.number_00 = stage;
        if (debug_battle_mode == 0) {
            if (battle_bank_is_boss == 1) {
                battle_helper_task_spawn(1);
            } else {
                battle_helper_task_spawn(0);
            }
        }
        if (debug_battle_mode != 0) {
            battle_event_file = encounter_data;
        } else {
            battle_event_file = file_load_whole(battle_event_path);
        }
        party_spirit->event_05 = battle_event_file->events_640[stage].entries_01[11].value_02;
        party_spirit->event_04 = battle_event_file->events_640[stage].entries_01[11].value_01;
        party_spirit->formation_00 = battle_event_file->events_640[stage].entries_01[11].kind_00;
        battle_event_file->events_640[stage].entries_01[11].value_02 = -1;
        battle_event_file->events_640[stage].entries_01[11].value_01 = -1;
        battle_event_file->events_640[stage].entries_01[11].kind_00 = 0xFF;
        block_copy_bytes(battle_formation->entries_02, battle_event_file->events_640[stage].entries_01, 0x25);
        battle_formation->formation_00 = -1;
        battle_formation->group_01 = battle_event_file->events_640[stage].group_00;
        party_spirit->group_01 = battle_formation->group_01;
        party_spirit->value_02 = party_derived_stats.value_2D7;
        party_spirit->value_03 = party_derived_stats.value_2D8;
    } else {
        battle_encounter_file = encounter_data;
        battle_helper_task_spawn(0);
        if (battle_setup.variant_02 == -1) {
            formation = battle_event_formation;
        } else {
            formation = &battle_encounter_file->formations[battle_setup.variant_02];
        }
        formation_id = party_derived_stats.formation_2D6;
        battle_formation->formation_00 = formation_id;
        if (formation_id == -1) {
            battle_formation->formation_00 = formation->id_00;
        }
        party_spirit->formation_00 = battle_formation->formation_00;
        party_spirit->value_02 = party_derived_stats.value_2D7;
        party_spirit->value_03 = party_derived_stats.value_2D8;
        battle_formation->group_01 = formation->group_01;
        party_spirit->group_01 = formation->group_01;
        i = 0;
        do {
            battle_formation->entries_02[i + 4].kind_00 = formation->enemies_02[i];
            i++;
        } while (i < 8);
    }

    battle_enemy_kinds_loaded[0] = -1;
    battle_enemy_kinds_loaded[1] = -1;
    battle_enemy_kinds_loaded[2] = -1;
    battle_enemy_kinds_loaded[3] = -1;
    for (i = 4; i <= 11; i++) {
        kind = (s8)battle_formation->entries_02[i].kind_00;
        if (kind == -1) {
            battle_slot_characters[i] = kind;
            battle_members[i] = 0;
            continue;
        }
        enemy = kind & 0xFF;
        battle_slot_characters[i] = enemy;
        slot = 0;
        known = battle_enemy_kinds_loaded;
        do {
            if (enemy == *known) {
                break;
            }
            if (*known == -1) {
                battle_enemy_kinds_loaded[slot] = enemy;
                if (battle_setup.variant_02 == -1) {
                    configs[slot] = fn_80077428_load_enemy(enemy);
                } else {
                    configs[slot] = battle_enemy_config_lookup(enemy);
                    if (configs[slot] == 0) {
                        /* The miss path scales the first directory offset by 0x2AC. */
                        configs[slot] = (Fn80077428EnemyData *)((u8 *)battle_encounter_file +
                            battle_encounter_file->directory[0].byte_offset * 0x2AC);
                    }
                }
                break;
            }
            slot++;
            known++;
        } while (slot < 4);
        object = arena_allocate_counted_flagged_list0(1, 0x114);
        battle_members[i] = object;
        battle_member_init_enemy(object, configs[slot]);
    }
}
