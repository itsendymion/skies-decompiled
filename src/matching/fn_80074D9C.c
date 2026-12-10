typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

void battle_name_flag_ma0_or_cr(signed char *name, void *owner)
{
    signed char first = name[0];
    s32 matches = 0;

    if ((first == 'M' || first == 'm') &&
        (name[1] == 'A' || name[1] == 'a')) {
        if (name[3] == '0') {
            matches = 1;
        }
    } else if ((first == 'C' || first == 'c') &&
               (name[1] == 'R' || name[1] == 'r')) {
        matches = 1;
    }

    if (matches != 0) {
        *(u32 *)((u8 *)owner + 0x34) |= 8;
    }
}
