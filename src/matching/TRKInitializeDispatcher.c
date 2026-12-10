typedef struct TRKDispatcherState {
    unsigned int command;
} TRKDispatcherState;

extern TRKDispatcherState lbl_8031AA40;

int TRKInitializeDispatcher(void) {
    lbl_8031AA40.command = 0x20;
    return 0;
}
