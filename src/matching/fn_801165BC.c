extern int player_change_request;

/* Post a player-change request (id, or 0x7FFFFFFF to restore) for player_change_execute. */
void player_change_post(int value) {
    player_change_request = value;
}
