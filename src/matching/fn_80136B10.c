typedef signed char s8;
extern unsigned char *ship_party_record(void);
int ship_party_selection_copy(s8 *output)
{
    int result = 0;
    s8 *source = (s8 *)ship_party_record();
    if (output != 0 && source != 0) {
        int index;
        for (index = 0; index < 4; index++) {
            int value = source[index];
            if (value < 0) break;
            output[index] = value;
        }
        result = index;
        while (index < 4) {
            output[index] = -1;
            index++;
        }
    }
    return result;
}
