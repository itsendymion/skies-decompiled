extern unsigned char player_model_path[];
extern void field_data_request(void* object, int value);

/*
 * Load "/player.mld" (player_model_path) through field_data_request with id 0x7FFF; the caller
 * stage_handler_find uses the owner pointer that retail leaves in r3.
 */
void player_model_request(void) {
    field_data_request(player_model_path, 0x7FFF);
}
