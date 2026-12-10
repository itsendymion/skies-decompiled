extern void sound_handle_stop(unsigned int handle);

/*
 * Stops an effect slot's sound handle through sound_handle_stop.
 */
void ship_effect_slot_stop_sound(unsigned int handle) {
    sound_handle_stop(handle);
}
