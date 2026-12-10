typedef unsigned int u32;
typedef signed int s32;

extern s32 table_find_fixed_width(void *table, void *key, s32 count, s32 width);
extern void debug_print_compiled_out(char *format, ...);

/* Fish-point texture cache: six slots of timer, reference count and texture,
 * translation-unit-local in retail (one section base). */
static s32 fish_point_popup_timers[6];
static s32 lbl_803033C8[6];
static u32 lbl_803033E0[6];
static u32 lbl_803033F8[6]; /* fourth table of the unit, used by field_ambience_task */

/* Matching-only emission-order aid: the unit's earlier functions touch the
 * timers and counts before the textures; the selector drops this text. */
s32 *fn_8009D190_table(s32 which)
{
    return which == 0 ? fish_point_popup_timers : lbl_803033C8;
}

void fish_point_popup_register(u32 texture)
{
    s32 slot;
    u32 empty;
    u32 key;

    key = texture;
    slot = table_find_fixed_width(lbl_803033E0, &key, 6, 4);
    if (slot == -1 || fish_point_popup_timers[slot] == 0) {
        empty = 0;
        slot = table_find_fixed_width(fish_point_popup_timers, &empty, 6, 4);
        if (slot == -1) {
            debug_print_compiled_out("Fish Point Texture Error");
        }
        lbl_803033E0[slot] = key;
        lbl_803033C8[slot] = 1;
    } else {
        lbl_803033C8[slot]++;
    }
    fish_point_popup_timers[slot] = 0x32;
}
