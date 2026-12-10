int memory_card_map_status(int value) {
    switch (value) {
    case -1:
    case 0:
        return 0;
    case -2:
        return 5;
    case -3:
        return 1;
    case -5:
        return 4;
    case -13:
    case -6:
        return 2;
    default:
        return 8;
    }
}
