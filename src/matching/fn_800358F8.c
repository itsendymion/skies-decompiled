extern int render_submit_flags;

/* Returns the render submit flags word render_submit_flags (the last
   effect_draw_textured_strip argument in battle_draw_quad_record/fn_80033A18). */
int battle_render_get_submit_flags(void) {
    return render_submit_flags;
}
