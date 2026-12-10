typedef void (*DBCommFunction)(void);

extern DBCommFunction gDBCommTable[];

void ReserveEXI2Port(void) {
    gDBCommTable[5]();
}
