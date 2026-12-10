extern unsigned int battle_party_member_mask(int mode);

int battle_party_mask_code(void)
{
    int result;

    switch (battle_party_member_mask(0)) {
    default:
        result = 0;
        break;
    case 17:
        result = 1;
        break;
    case 11:
        result = 2;
        break;
    case 19:
        result = 3;
        break;
    case 35:
        result = 4;
        break;
    case 9:
        result = 5;
        break;
    case 1:
        result = 6;
        break;
    case 33:
        result = 7;
        break;
    case 2:
        result = 8;
        break;
    }

    return result;
}
