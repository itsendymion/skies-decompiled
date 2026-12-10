extern unsigned char *ship_rank_panel;

/* Ask the panel task to finish: state 2 leads to 0xFF and the end flag
   in ship_rank_panel_task. */
void ship_rank_panel_request_finish(void) {
    /* task state byte +0x19 */
    ship_rank_panel[0x19] = 2;
}
