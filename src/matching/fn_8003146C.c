typedef signed char s8;

int battle_action_reverses_value(s8 action)
{
    switch (action) {
    case 0:
    case 4:
    case 6:
    case 8:
    case 17:
    case 44:
    case 62:
    case 65:
    case 66:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
        return 1;
    default:
        return 0;
    }
}
