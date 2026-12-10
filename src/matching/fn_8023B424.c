extern void fn_8023B44C(unsigned int result);
extern unsigned int DVDLowStopMotor(void (*callback)(unsigned int));

void fn_8023B424(void) {
    DVDLowStopMotor(fn_8023B44C);
}
