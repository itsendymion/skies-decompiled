extern char game_progress[];
extern char *party_title_name_record(int);

/*
 * Returns the current Vyse title string (party_title_name_record indexes the title
 * table vyse_titles through party_work_out_vyse_title and ignores its argument).
 */
char *party_current_title_name(void) {
    return party_title_name_record(*(short *)(game_progress + 0x348));
}
