typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct BattleRollHitBetweenRecordsRecord {
  char pad_00[0x1C];
  u32 flags_1C;
  char pad_20[0x66];
  s16 field_86;
  char pad_88[0x12];
  s16 field_9A;
  s16 field_9C;
  char pad_9E[0x10];
  s16 field_AE;
} BattleRollHitBetweenRecordsRecord;

extern char vyse_titles[];
typedef struct {
  char unknown00[6];
  s16 mode;
  char unknown08[24];
} Slot;
extern Slot battle_command_records[];
extern char game_progress[];
extern BattleRollHitBetweenRecordsRecord *battle_members[];

extern int party_work_out_vyse_title(void);
extern int game_rand(void);

int battle_roll_hit_between_records(s16 arg0, s16 arg1) {
  int source_index = arg0;
  int roll;
  s16 limit;
  s16 left_field;
  s16 right_field;
  int result;

  left_field = battle_members[source_index]->field_9A;
  right_field = battle_members[arg1]->field_9C;

  if (arg1 <= 3 && *(s8 *)(game_progress + 0x328 + arg1) == 0) {
    right_field += *(s16 *)(vyse_titles + ((s8)party_work_out_vyse_title() * 0x22) + 0x1E);
  }

  roll = game_rand() % 101;
  limit = ((100 - left_field) + right_field) / 2;
  if (roll >= limit) {
    result = 1;
    if (battle_command_records[source_index].mode == 0) {
      roll = game_rand() % 101;
      if (roll <= battle_members[source_index]->field_86) {
        result = 2;
      }
    }
  } else {
    result = 0;
    if (!(battle_members[arg1]->field_AE & 0x800) ||
        (battle_members[arg1]->flags_1C & 0x4C00)) {
      result = 1;
    }
  }

  return result;
}
