extern void file_request_pump_queue(void);

/*
 * Pumps the file-request queue once (file_request_pump_queue).
 */
void file_request_pump_once(void) {
    file_request_pump_queue();
}
