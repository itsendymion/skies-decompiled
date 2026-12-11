#include "fn_801CD_family_common.h"

typedef struct EffectDrawStripOrLoopEntry {
    u8 pad_00[8];
    f32 value_08;
} EffectDrawStripOrLoopEntry;

typedef struct EffectDrawStripOrLoopResource {
    u8 pad_00[4];
    u32 count_04;
} EffectDrawStripOrLoopResource;

extern void render_texture_select_list(EffectDrawStripOrLoopResource *resource);
extern void render_texture_bind_current_list(s16 index);
typedef struct Geometry {
    EffectDrawStripOrLoopEntry *vertices;
} Geometry;

/* The route state occupies 0x14 bytes; only its first field is read here. */
typedef struct RouteState {
    s32 route;
    u8 remaining[0x10];
} RouteState;
extern RouteState party_route;
extern void line_mesh_draw_strip_or_loop(Geometry *geometry, s32 count, u32 mode);

void effect_draw_strip_or_loop(Geometry *geometry, s32 count, u32 mode, s32 flags,
    EffectDrawStripOrLoopResource *resource, s16 index) {
    f32 average;
    s32 i;
    s16 selected;
    EffectDrawStripOrLoopEntry *entries;

    if (count <= 0) {
        return;
    }
    entries = geometry->vertices;
    if ((flags & 0x00800000) == 0) {
        i = 0;
        average = lbl_8034BD18;
        for (; i < count; i++) {
            average += entries->value_08;
            entries++;
        }
        average /= (f32)count;
    } else {
        average = entries[0].value_08;
    }

    if (party_route.route < 500 || party_route.route > 599) {
        flags |= 0x1000;
    }

    if (deferred_sorting_on != 0 && (flags & 0x00001000) != 0) {
        if ((mode & 0x40) != 0) {
            if ((flags & 0x8000) != 0) {
                FLUSH_BUFFER(3);
                material_set_pointer((void *)0, 1);
                material_set_draw_parameters(6, draw_alpha_threshold, 0, 6, draw_alpha_threshold, 1);
                draw_context_reapply();
                if ((mode & 0x80000000) != 0) {
                    selected = index;
                    if (resource != 0) {
                        render_texture_select_list(resource);
                        if (resource->count_04 <= (u16)index) {
                            selected = resource->count_04 - 1;
                        }
                    }
                    render_texture_bind_current_list(selected);
                }
                line_mesh_draw_strip_or_loop(geometry, count, mode);
                material_set_pointer((void *)0, 1);
                material_set_draw_parameters(4, 0, 0, 7, 0, 1);
                display_list_note_drawn(1);
                if (deferred_nodes_used < 0x400 &&
                    deferred_arena_size > deferred_arena_used &&
                    deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                    deferred_register_list(1, lbl_8034BD1C + average);
                }
                display_list_note_drawn(0);
                return;
            } else {
                FLUSH_BUFFER(3);
                if ((flags & 0x00004000) != 0) {
                    render_set_depth_test(1, 3, 0);
                }
                draw_context_reapply();
                if ((mode & 0x80000000) != 0) {
                    selected = index;
                    if (resource != 0) {
                        render_texture_select_list(resource);
                        if (resource->count_04 <= (u16)index) {
                            selected = resource->count_04 - 1;
                        }
                    }
                    render_texture_bind_current_list(selected);
                }
                line_mesh_draw_strip_or_loop(geometry, count, mode);
                render_set_depth_test(1, 3, 1);
                display_list_note_drawn(1);
                if (party_route.route >= 500 && party_route.route <= 599) {
                    if (deferred_nodes_used < 0x400 &&
                        deferred_arena_size > deferred_arena_used &&
                        deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                        deferred_register_list(7, lbl_8034BD1C + average);
                    }
                } else {
                    if (deferred_nodes_used < 0x400 &&
                        deferred_arena_size > deferred_arena_used &&
                        deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                        deferred_register_list(8, lbl_8034BD1C + average);
                    }
                }
                display_list_note_drawn(0);
                return;

            }
        } else if ((flags & 0x100) != 0) {
            FLUSH_BUFFER(2);
            draw_context_reapply();
            if ((mode & 0x80000000) != 0) {
                selected = index;
                if (resource != 0) {
                    render_texture_select_list(resource);
                    if (resource->count_04 <= (u16)index) {
                        selected = resource->count_04 - 1;
                    }
                }
                render_texture_bind_current_list(selected);
            }
            line_mesh_draw_strip_or_loop(geometry, count, mode);
            display_list_note_drawn(1);
            if (deferred_nodes_used < 0x400 &&
                deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(0, lbl_8034BD1C + average);
            }
            display_list_note_drawn(0);
            return;
        } else {
            draw_context_reapply();
            if ((mode & 0x80000000) != 0) {
                selected = index;
                if (resource != 0) {
                    render_texture_select_list(resource);
                    if (resource->count_04 <= (u16)index) {
                        selected = resource->count_04 - 1;
                    }
                }
                render_texture_bind_current_list(selected);
            }
            line_mesh_draw_strip_or_loop(geometry, count, mode);
            return;
        }
    }

    draw_context_reapply();
    if ((mode & 0x80000000) != 0) {
        selected = index;
        if (resource != 0) {
            render_texture_select_list(resource);
            if (resource->count_04 <= (u16)index) {
                selected = resource->count_04 - 1;
            }
        }
        render_texture_bind_current_list(selected);
    }
    line_mesh_draw_strip_or_loop(geometry, count, mode);
}
