int ship_state_map_six(int value) {
    int result = -1;

    switch (value) {
    case 0:
        result = 4;
        break;
    case 1:
        result = 3;
        break;
    case 2:
        result = 6;
        break;
    case 3:
        result = 5;
        break;
    case 4:
        result = 7;
        break;
    case 5:
        result = 8;
        break;
    }

    return result;
}
