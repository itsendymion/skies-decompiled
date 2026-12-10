typedef int s32;

typedef struct DBCommTable {
    void *initialize_func;
    void *initinterrupts_func;
    void *peek_func;
    void *read_func;
    void *write_func;
    void *open_func;
    void *close_func;
} DBCommTable;

extern DBCommTable gDBCommTable;

extern void OSReport(const char *format, ...);
extern s32 Hu_IsStub(void);
extern s32 AMC_IsStub(void);

extern void DBInitComm(void);
extern void DBInitInterrupts(void);
extern void DBQueryData(void);
extern void DBRead(void);
extern void DBWrite(void);
extern void DBOpen(void);
extern void DBClose(void);

extern void EXI2_Init(void);
extern void EXI2_EnableInterrupts(void);
extern void EXI2_Poll(void);
extern void EXI2_ReadN(void);
extern void EXI2_WriteN(void);
extern void EXI2_Reserve(void);
extern void EXI2_Unreserve(void);

extern const char lbl_802DA088[];
extern const char lbl_802DA0AC[];

s32 InitMetroTRKCommTable(s32 hardware_id) {
    s32 is_stub;

    if (hardware_id == 1) {
        OSReport(lbl_802DA088);
        is_stub = Hu_IsStub();
        gDBCommTable.initialize_func = DBInitComm;
        gDBCommTable.initinterrupts_func = DBInitInterrupts;
        gDBCommTable.peek_func = DBQueryData;
        gDBCommTable.read_func = DBRead;
        gDBCommTable.write_func = DBWrite;
        gDBCommTable.open_func = DBOpen;
        gDBCommTable.close_func = DBClose;
    } else {
        OSReport(lbl_802DA0AC);
        is_stub = AMC_IsStub();
        gDBCommTable.initialize_func = EXI2_Init;
        gDBCommTable.initinterrupts_func = EXI2_EnableInterrupts;
        gDBCommTable.peek_func = EXI2_Poll;
        gDBCommTable.read_func = EXI2_ReadN;
        gDBCommTable.write_func = EXI2_WriteN;
        gDBCommTable.open_func = EXI2_Reserve;
        gDBCommTable.close_func = EXI2_Unreserve;
    }

    return is_stub;
}
