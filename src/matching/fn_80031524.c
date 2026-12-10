typedef signed short s16;

int battle_id_in_listed_groups(s16 value) {
    switch (value) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 24:
    case 25:
    case 26:
    case 62:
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
