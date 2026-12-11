#include "battle/encounter_file.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleEnemyConfigLookupStage {
    s16 number_00;
    s16 variant_02;
    u8 pad_04[0x0C];
} BattleEnemyConfigLookupStage;

extern BattleEnemyConfigLookupStage battle_setup;
extern BattleEventFile *battle_event_file;
extern BattleSceneFile *battle_encounter_file;

extern int fn_8025CB24(char *destination, const char *format, ...);
extern s32 file_exists_on_disc(char *path);
extern u32 file_load_whole(char *path);

/* Matching-only emission-order aid: battle_setup_members_and_formation opens the translation-unit
 * pool `lbl_802B07C8` with these names; the function selector drops this
 * helper's text and the unit owns no literal bytes. */
const char *fn_80077B88_names(s32 which)
{
    switch (which) {
    case 0:
        return "/battle/epevent.evp";
    case 1:
        return "../battle/ebinit%03d.dat";
    case 2:
        return "../battle/ecinit000.dat";
    default:
        return "../battle/ecinit%03d.dat";
    }
}

u32 battle_enemy_config_lookup(u8 index)
{
    char path[0x20];
    BattleEnemyDirectoryEntry *entry;
    BattleEnemyDirectoryEntry *table;
    s32 count;
    s32 i;
    s32 number;
    s32 file;

    number = index;
    if (battle_setup.number_00 != -1) {
        entry = battle_event_file->directory;
        table = battle_event_file->directory;
    } else if (battle_setup.variant_02 == -1) {
        if (number >= 0x80) {
            file = number - 0x80;
            fn_8025CB24(path, "../battle/ebinit%03d.dat", file);
            if (file_exists_on_disc(path) == 0) {
                fn_8025CB24(path, "../battle/ecinit000.dat", file);
            }
            return file_load_whole(path);
        }
        fn_8025CB24(path, "../battle/ecinit%03d.dat", number);
        if (file_exists_on_disc(path) == 0) {
            fn_8025CB24(path, "../battle/ecinit000.dat", number);
        }
        return file_load_whole(path);
    } else {
        entry = battle_encounter_file->directory;
        table = battle_encounter_file->directory;
    }
    count = 0x54;
    if (battle_setup.number_00 != -1) {
        count = 0xC8;
    }
    for (i = 0; i < count; i++, entry++) {
        if (entry->enemy_id == number) {
            return entry->byte_offset + (u32)table;
        }
    }
    return 0;
}
