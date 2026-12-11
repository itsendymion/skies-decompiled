typedef struct {
    unsigned int value;
} FileRequestIsCompleteUnk;

/*
 * Returns 1 when a file-request owner has completed; file_request_pump_queue clears
 * the owner's path word (+0x00) when it retires the request.
 */
int file_request_is_complete(FileRequestIsCompleteUnk *arg0) {
    return !(int)arg0->value;
}
