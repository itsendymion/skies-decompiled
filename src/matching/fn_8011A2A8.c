extern unsigned char lbl_802B31A8[];
extern void field_data_request(void* object, int value);

/*
 * Load "/player.mld" (lbl_802B31A8) through field_data_request with id 0x7FFF; the caller
 * stage_handler_find uses the owner pointer that retail leaves in r3.
 */
void player_model_request(void) {
    field_data_request(lbl_802B31A8, 0x7FFF);
}
