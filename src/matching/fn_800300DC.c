typedef signed int s32;

extern void texture_cache_reset(s32 arg0);

/* Resets the shared resource-entry tables (battle state 1);
   texture_cache_reset ignores its argument. */
void battle_resource_tables_reset(void) {
    texture_cache_reset(1000);
}
