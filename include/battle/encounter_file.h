#ifndef BATTLE_ENCOUNTER_FILE_H
#define BATTLE_ENCOUNTER_FILE_H

typedef struct BattleEnemyDirectoryEntry {
    signed int enemy_id;
    unsigned int byte_offset;
} BattleEnemyDirectoryEntry;

typedef struct BattleFormation {
    unsigned char id_00;
    unsigned char group_01;
    unsigned char enemies_02[8];
} BattleFormation;

typedef struct BattleEncounterSlot {
    unsigned char kind_00;
    signed char value_01;
    signed char value_02;
} BattleEncounterSlot;

typedef struct BattleEvent {
    unsigned char group_00;
    BattleEncounterSlot entries_01[12];
} BattleEvent;

typedef struct BattleEventFile {
    BattleEnemyDirectoryEntry directory[200];
    BattleEvent events_640[256];
} BattleEventFile;

typedef struct BattleSceneFile {
    BattleEnemyDirectoryEntry directory[84];
    BattleFormation formations[];
} BattleSceneFile;

#endif
