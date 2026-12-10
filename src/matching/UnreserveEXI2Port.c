typedef void (*DBCommFunction)(void);

extern DBCommFunction gDBCommTable[];

void UnreserveEXI2Port(void) {
    gDBCommTable[6]();
}
