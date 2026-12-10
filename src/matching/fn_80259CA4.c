typedef struct DBCommTable {
    void *field_00;
    int (*call_04)(void);
} DBCommTable;

extern DBCommTable gDBCommTable;

int fn_80259CA4(void) {
    return gDBCommTable.call_04();
}
