typedef struct TRKState {
    unsigned char pad00[0xA0];
    void *input_pending_ptr;
} TRKState;

extern TRKState gTRKState;

void TRKTargetSetInputPendingPtr(void *input_pending_ptr) {
    gTRKState.input_pending_ptr = input_pending_ptr;
}
