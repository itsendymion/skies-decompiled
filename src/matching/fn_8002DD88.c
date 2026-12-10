/* No-op effect handler: fills 18 kind slots of battle_effect_handlers, the effect-kind
   table battle_effect_apply dispatches through as void (*)(Effect *, s16). */
void battle_effect_handler_noop(void) {
}
