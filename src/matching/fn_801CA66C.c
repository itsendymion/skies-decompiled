typedef signed char s8;

typedef struct EndingFillCreditEntriesState {
    char pad[0x24];
    int *values;
} EndingFillCreditEntriesState;

extern int flag_40f_test(s8 selector);
extern int ending_credit_entry_kinds[];

void ending_fill_credit_entries(EndingFillCreditEntriesState *state)
{
    int i;
    int offset;
    int j;

    for (i = 0; i < 0x21; i++) {
        state->values[i + 8] = i;
    }
    for (; i < 0x24; i++) {
        state->values[i + 8] = 0;
    }
    j = 0;
    offset = 0x20;
    for (; j < 0x16; offset += 4, j++) {
        if (flag_40f_test((s8)j) != 0) {
            *(int *)((char *)state->values + offset + 0x20) = ending_credit_entry_kinds[j];
        } else {
            *(int *)((char *)state->values + offset + 0x20) = 0;
        }
    }
}
