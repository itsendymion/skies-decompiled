#include "fn_801CD_family_common.h"

typedef struct EffectSubmitLinePacketVertex {
    f32 field_00;
    f32 field_04;
    f32 field_08;
} EffectSubmitLinePacketVertex;

typedef struct EffectSubmitLinePacketPacket {
    EffectSubmitLinePacketVertex *vertices;
} EffectSubmitLinePacketPacket;

extern void line_mesh_draw(EffectSubmitLinePacketPacket *packet, s32 count, s32 resource);

void effect_submit_line_packet(EffectSubmitLinePacketPacket *packet, s32 count, s32 resource, s32 flags) {
    s32 i;
    f32 average;

    if (count <= 0) {
        return;
    }

    if ((flags & 0x00800000) == 0) {
        i = 0;
        average = lbl_8034BD18;
        for (; i < count; i++) {
            average += packet->vertices[i].field_08;
        }
        average /= count;
    } else {
        average = packet->vertices[0].field_08;
    }

    if (deferred_sorting_on != 0 && (flags & 0x1000) != 0) {
        if ((resource & 0x40) == 0) {
            if ((flags & 0x100) != 0) {
                FLUSH_BUFFER(2);

                draw_context_reapply();
                line_mesh_draw(packet, count, resource);
                display_list_note_drawn(1);

                if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
                    deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                    deferred_register_list(0, lbl_8034BD1C + average);
                }
                display_list_note_drawn(0);
            } else {
                draw_context_reapply();
                line_mesh_draw(packet, count, resource);
            }
        } else if ((flags & 0x8000) != 0) {
            FLUSH_BUFFER(3);

            material_set_pointer((void *)0, 1);
            material_set_draw_parameters(6, draw_alpha_threshold, 0, 6, draw_alpha_threshold, 1);
            draw_context_reapply();
            line_mesh_draw(packet, count, resource);
            material_set_pointer((void *)0, 1);
            material_set_draw_parameters(4, 0, 0, 7, 0, 1);
            display_list_note_drawn(1);

            if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(1, lbl_8034BD1C + average);
            }
            display_list_note_drawn(0);
        } else {
            FLUSH_BUFFER(3);

            if ((flags & 0x4000) != 0) {
                render_set_depth_test(1, 3, 0);
            }
            draw_context_reapply();
            line_mesh_draw(packet, count, resource);
            render_set_depth_test(1, 3, 1);
            display_list_note_drawn(1);

            if (deferred_nodes_used < 0x400 && deferred_arena_size > deferred_arena_used &&
                deferred_arena_exists != 0 && deferred_sorting_on != 0) {
                deferred_register_list(8, lbl_8034BD1C + average);
            }
            display_list_note_drawn(0);
        }
    } else {
        draw_context_reapply();
        line_mesh_draw(packet, count, resource);
    }
}
