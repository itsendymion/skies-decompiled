extern void OSReport(const char *message, ...);

void TRK_board_display(const char *message) {
    OSReport(message);
}
