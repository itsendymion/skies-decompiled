extern void ship_effect_slot_stop_sound(unsigned int handle);

void ship_effects_stop_all_forward(unsigned int handle) {
    ship_effect_slot_stop_sound(handle);
}
