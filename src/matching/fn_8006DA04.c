typedef int s32;

int battle_mld_file_id_is_special(s32 count) {
    s32 kind = count / 100;

    switch (kind) {
    case 0:
    case 1:
    case 5:
    case 1002:
        return 1;
    }

    switch (count / 100000) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 13:
    case 14:
    case 17:
    case 18:
    case 21:
    case 22:
    case 50:
    case 51:
    case 99:
        return 1;
    }

    switch (kind) {
    case 23034:
        return 1;
    }

    return 0;
}
