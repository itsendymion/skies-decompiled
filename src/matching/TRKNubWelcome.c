static const char WelcomeMessage[] = "MetroTRK for GAMECUBE v0.10";

extern void TRK_board_display(const char *message);

void TRKNubWelcome(void) {
    TRK_board_display(WelcomeMessage);
}
