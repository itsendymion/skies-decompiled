typedef signed int s32;

extern unsigned char battle_light_registry[0x40];

void *memset(void *dest, s32 value, unsigned long count);
void light_bank1_set_second_word(s32 arg0);
void light_bank1_switch(s32 arg0, s32 arg1);
void light_bank2_set_second_word(s32 arg0);
void light_bank2_switch(s32 arg0, s32 arg1);

/* Clears the four-slot registry and resets both effect-state banks
   (word 1 = 4, all states to mode 0). */
void battle_light_registry_reset(void) {
    memset(battle_light_registry, 0, sizeof(battle_light_registry));
    light_bank1_set_second_word(4);
    light_bank1_switch(0, 0);
    light_bank2_set_second_word(4);
    light_bank2_switch(0, 0);
}
