typedef signed char s8;
typedef signed short s16;

extern s8 game_progress[];
extern int battle_previous_route_mapped(void);

s16 battle_stv_family_base(void)
{
    s8 result = 0;
    s8 category = 0;
    s8 index = 0;

    while (index < 4) {
        s8 value = game_progress[index + 0x328];

        switch (value) {
        case 4:
            category = 2;
            index = 99;
            break;
        case 5:
            category = 4;
            index = 99;
            break;
        }

        index++;
    }

    switch (battle_previous_route_mapped()) {
    case 4:
        result = 6;
        break;
    case 23:
        result = 6;
        break;
    case 27:
        result = 12;
        break;
    case 17:
    case 18:
        result = 12;
        break;
    case 19:
        result = 14;
        break;
    case 12:
    case 24:
    case 25:
        result = 18;
        break;
    case 29:
        result = 24;
        break;
    case 13:
        result = 26;
        break;
    case 21:
        result = 28;
        break;
    case 30:
    case 35:
    case 40:
    case 45:
        result = 34;
        break;
    case 50:
        result = 40;
        break;
    case 65:
        result = 46;
        break;
    case 70:
        result = 52;
        break;
    case 85:
        result = 58;
        break;
    case 105:
        result = 64;
        break;
    case 110:
        result = (category == 4) ? 28 : 70;
        break;
    default:
        break;
    }

    return (s16)(category + result);
}
