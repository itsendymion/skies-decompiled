extern void* battle_character_resolve_partner(void* object);
extern void battle_actor_collect_flags(void* object, void* value);

/* Computes response flags for the object table entry that battle_character_resolve_partner
   resolves from `object` (callers: battle_actor_route_result_flags, battle_actor_route_dispatch). */
void battle_object_response_flags(void* object, void* value) {
    battle_actor_collect_flags(battle_character_resolve_partner(object), value);
}
