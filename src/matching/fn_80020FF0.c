typedef signed char s8;
typedef unsigned int u32;

extern s8 game_progress[];
extern s8 battle_character_find_by_class(s8 value);

u32 battle_party_member_mask(int mode)
{
    u32 mask = 0;

    if (mode != 0) {
        s8 index;

        for (index = 0; index < 4; index++) {
            switch (game_progress[index + 0x328]) {
            case 0:
                mask |= 0x01;
                break;
            case 1:
                mask |= 0x02;
                break;
            case 2:
                mask |= 0x04;
                break;
            case 3:
                mask |= 0x08;
                break;
            case 4:
                mask |= 0x10;
                break;
            case 5:
                mask |= 0x20;
                break;
            default:
                break;
            }
        }

        return mask;
    }

    if (battle_character_find_by_class(0) >= 0) {
        mask |= 0x01;
    }
    if (battle_character_find_by_class(1) >= 0) {
        mask |= 0x02;
    }
    if (battle_character_find_by_class(3) >= 0) {
        mask |= 0x08;
    }
    if (battle_character_find_by_class(4) >= 0) {
        mask |= 0x10;
    }
    if (battle_character_find_by_class(5) >= 0) {
        mask |= 0x20;
    }

    return mask;
}
