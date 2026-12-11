typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct BattleCharacterActionArchiveNameHeader {
    u8 pad_00[0x10];
    char *name_10;
    u8 pad_14[0x38];
    s16 *record_4C;
} BattleCharacterActionArchiveNameHeader;

typedef struct BattleCharacterActionArchiveNameObject {
    u8 pad_00[0x24];
    BattleCharacterActionArchiveNameHeader *header_24;
} BattleCharacterActionArchiveNameObject;

extern s8 battle_name_classify_six_pairs(char *name);
extern s16 battle_action_id_range_group(s16 id);
extern void fn_8025CB24(char *buffer, char *format, ...);
extern void fn_8025F120(char *destination, char *source);

void battle_character_action_archive_name(BattleCharacterActionArchiveNameObject *object, s16 kind, s16 variant, char *name)
{
    char letter;
    s16 *record;
    s16 clamped;

    letter = 'D';
    if (battle_name_classify_six_pairs(object->header_24->name_10 + 0xC) < 0) {
        letter = 'F';
    }
    record = object->header_24->record_4C;
    switch (kind) {
    case 0x18:
        fn_8025CB24(name, "D%02d%03d00.MLK", kind, variant);
        break;
    case 0x1A:
    case 0x1B:
    case 0x1C:
        fn_8025F120(name, "PCWIN.MLK");
        break;
    default:
        clamped = variant;
        if (clamped < 0) {
            clamped = 0;
        }
        fn_8025CB24(name, "%c%02d%03d%02X.MLK", letter, kind, clamped,
                    battle_action_id_range_group(record[1]));
        break;
    }
}
