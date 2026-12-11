typedef signed char s8;
typedef signed short s16;
typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandGoesFirstClassState {
    u32 state;
    char pad_04[2];
    s16 value;
    char pad_08[0x18];
} BattleCommandGoesFirstClassState;

typedef struct BattleCommandGoesFirstClassType {
    char pad_00[0x18];
    s8 field_18;
    char pad_19[0x17];
} BattleCommandGoesFirstClassType;

extern BattleCommandGoesFirstClassState battle_command_records[];
extern BattleCommandGoesFirstClassType magic_records[];
extern s16 battle_resource_class_byte(s16 index);

s32 battle_command_goes_first_class(s32 index) {
    switch (battle_command_records[index].state) {
    case 4:
        return 1;

    case 6:
        if (index <= 3) {
            return 2;
        }
        break;

    case 2:
        if (magic_records[(u8)battle_command_records[index].value].field_18 == 2) {
            return 2;
        }
        break;

    case 12:
        switch ((u8)battle_resource_class_byte(battle_command_records[index].value)) {
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x2A:
        case 0x43:
            return 2;
        }
        break;

    case 8:
        if (battle_command_records[index].value == 0x3D) {
            return 2;
        }
        break;
    }

    return 0;
}
