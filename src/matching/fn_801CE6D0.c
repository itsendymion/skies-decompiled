#include "fn_801CD_family_common.h"

typedef struct EffectDrawTexturedStripEntry {
    u8 pad_00[8];
    f32 value_08;
    u8 pad_0c[12];
} EffectDrawTexturedStripEntry;

typedef struct EffectDrawTexturedStripResource {
    u8 pad_00[4];
    u32 count_04;
} EffectDrawTexturedStripResource;

extern void render_texture_select_list(EffectDrawTexturedStripResource *resource);
extern void render_texture_bind_current_list(s16 index);
extern void primitive_textured_strip_3d(void *entries, s32 count, s32 mode);

void effect_draw_textured_strip(EffectDrawTexturedStripResource *resource, s16 index,
                 EffectDrawTexturedStripEntry *entries, s32 count, s32 mode, s32 flags) {
    f32 average;
    s32 i;

    if (count <= 0) {
        return;
    }
    if ((flags & 0x00800000) == 0) {
        average = lbl_8034BD18;
        for (i = 0; i < count; i++) {
            average += entries[i].value_08;
        }
        average /= (f32)count;
    } else {
        average = entries[0].value_08;
    }

    if (deferred_sorting_on != 0 && (flags & 0x00001000) != 0) {
        if (mode == 0) {
            if ((flags & 0x00000100) != 0) {
                FLUSH_BUFFER(2);
                draw_context_reapply();
                if (resource != 0) {
                    render_texture_select_list(resource);
                    if (resource->count_04 <= (u16)index) {
                        index = resource->count_04 - 1;
                    }
                }
                render_texture_bind_current_list(index);
                primitive_textured_strip_3d(entries, count, mode);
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
                if (resource != 0) {
                    render_texture_select_list(resource);
                    if (resource->count_04 <= (u16)index) {
                        index = resource->count_04 - 1;
                    }
                }
                render_texture_bind_current_list(index);
                primitive_textured_strip_3d(entries, count, mode);
                return;
            }
        } else if ((flags & 0x00008000) != 0) {
            FLUSH_BUFFER(3);
            material_set_pointer((void *)0, 1);
            material_set_draw_parameters(6, draw_alpha_threshold, 0, 6, draw_alpha_threshold, 1);
            draw_context_reapply();
            if (resource != 0) {
                render_texture_select_list(resource);
                if (resource->count_04 <= (u16)index) {
                    index = resource->count_04 - 1;
                }
            }
            render_texture_bind_current_list(index);
            primitive_textured_strip_3d(entries, count, mode);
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
            if (resource != 0) {
                render_texture_select_list(resource);
                if (resource->count_04 <= (u16)index) {
                    index = resource->count_04 - 1;
                }
            }
            render_texture_bind_current_list(index);
            primitive_textured_strip_3d(entries, count, mode);
            render_set_depth_test(1, 3, 1);
            display_list_note_drawn(1);
            if (deferred_nodes_used < 0x400 &&
                deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(8, lbl_8034BD1C + average);
            }
            display_list_note_drawn(0);
            return;
        }
    } else {
        s32 state_mask;

        state_mask = flags & 0x00004000;
        if (state_mask != 0) {
            render_set_depth_test(1, 3, 0);
        }
        draw_context_reapply();
        if (resource != 0) {
            render_texture_select_list(resource);
            if (resource->count_04 <= (u16)index) {
                index = resource->count_04 - 1;
            }
        }
        render_texture_bind_current_list(index);
        primitive_textured_strip_3d(entries, count, mode);
        if (state_mask != 0) {
            render_set_depth_test(1, 3, 1);
        }
    }
}
