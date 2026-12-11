typedef signed char s8;
typedef signed short s16;
typedef int s32;

typedef struct BattleSlotCommandClassState {
    s32 state;
    char pad_04[0x1C];
} BattleSlotCommandClassState;

typedef struct BattleSlotCommandClassChild {
    char pad_00[0x58];
    s8 field_58;
} BattleSlotCommandClassChild;

typedef struct BattleSlotCommandClassRecord {
    char pad_00[0xB6];
    s16 field_B6;
    char pad_B8[0x58];
    BattleSlotCommandClassChild* child_110;
} BattleSlotCommandClassRecord;

extern BattleSlotCommandClassState battle_command_records[];
extern BattleSlotCommandClassRecord* battle_members[];
extern s8 weapon_records[];
extern s8 battle_status_effects[];

s32 battle_slot_command_resource_byte(s16 arg0);

/* Returns a signed class byte for battle slot `index`. For command kind 3,
   party slots (0..3) go through weapon_records and battle_status_effects, and enemy
   slots read child_110->field_58, with -1 mapped to 0. Other kinds use
   battle_slot_command_resource_byte. Caller: battle_command_source_classify. */
s32 battle_slot_command_class(s32 index) {
    s32 value;

    switch (battle_command_records[index].state) {
    case 3:
        if (index <= 3) {
            value = weapon_records[battle_members[index]->field_B6 * 0x20 + 0x15];
            if (value == -1) {
                return 0;
            }
            return battle_status_effects[value * 0x14 + 0x11];
        }

        value = battle_members[index]->child_110->field_58;
        if (value != -1) {
            goto done;
        }
        value = 0;
    done:
        return value;

    default:
        return (s8)battle_slot_command_resource_byte((s16)index);
    }
}
