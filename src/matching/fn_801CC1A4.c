typedef struct {
    unsigned int value;
} Unk801CC1A4;

/*
 * Returns 1 when a file-request owner has completed; file_request_pump_queue clears
 * the owner's path word (+0x00) when it retires the request.
 */
int file_request_is_complete(Unk801CC1A4 *arg0) {
    return !(int)arg0->value;
}
