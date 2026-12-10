typedef unsigned char u8;

typedef struct DVDIdState {
    u8 pad0[8];
    u8 value8;
} DVDIdState;

extern DVDIdState* IDShouldBe_80347A04;
extern void fn_8023B990(void);
extern void fn_8023A2B0(u8 value, int length, void (*callback)(void));

void fn_8023B684(void) {
    fn_8023A2B0(IDShouldBe_80347A04->value8, 10, fn_8023B990);
}
