extern void cbForStateMotorStopped_8023BC64(void);
extern void DVDLowWaitCoverClose(void (*callback)(void));

void fn_8023BC3C(void) {
    DVDLowWaitCoverClose(cbForStateMotorStopped_8023BC64);
}
