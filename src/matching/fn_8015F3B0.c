typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;
typedef unsigned char u8;

typedef struct ActorDrawAttachmentsTarget {
    u8 pad_000[0x1C];
    f32 value_1C;
    u8 pad_020[0x156];
    u16 id_176;
} ActorDrawAttachmentsTarget;

typedef struct ActorDrawAttachmentsChild {
    u8 pad_00[0x2C];
    u32* flags_2C;
} ActorDrawAttachmentsChild;

typedef struct ActorDrawAttachmentsRoot {
    u32 flags_00;
    u8 pad_004[0x80];
    ActorDrawAttachmentsChild* child_84;
    ActorDrawAttachmentsChild* child_88;
    ActorDrawAttachmentsChild* child_8C;
    u8 pad_090[0x04];
    s32 enabled_94;
    u8 matrix_98[0x40];
    void* value_D8;
    void* payload_DC;
    s32 enabled_E0;
    u8 matrix_E4[0x40];
    void* value_124;
    void* payload_128;
    s32 enabled_12C;
    u8 matrix_130[0x40];
    void* value_170;
    void* payload_174;
    u8 pad_178[0xE8];
    void (*callback_260)(ActorDrawAttachmentsTarget*, s32);
} ActorDrawAttachmentsRoot;

extern f32 lbl_8034AA44;
extern ActorDrawAttachmentsRoot* attachment_draw_root;
extern void* player_input_diverted;

extern void follower_place_beside_ship(ActorDrawAttachmentsTarget* target);
extern void player_object_draw(ActorDrawAttachmentsTarget* target);
extern void attachment_node_draw_hook(void* value);
extern void frame_callbacks_remove(void (*callback)(void*));
extern void frame_callbacks_add(void (*callback)(void*));
extern void draw_context_pop(s32 value);
extern void model_draw_with_staged_command(u16 id, void* payload);
extern void route_object_push_draw_context(ActorDrawAttachmentsTarget* target);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
/* render_matrix_copy(destination, source): copies the matrix `source` into
   `destination`, or into the current matrix when `destination` is 0. */
extern void render_matrix_copy(s32 destination, void* source);
extern void render_matrix_pop(void);
extern void render_matrix_push(void);
extern void render_texture_select_list(void* value);

/*
 * Draws an actor (player_object_draw) and, when attachment slots are enabled,
 * captures their nodes' matrices during that draw and then draws each slot's
 * attached model at the captured matrix. Called from script_actor_step.
 */
void actor_draw_attachments(ActorDrawAttachmentsTarget* target, ActorDrawAttachmentsRoot* root) {
    void* saved;

    if (root->callback_260 != 0) {
        root->callback_260(target, 0);
        return;
    }

    if (target == 0) {
        return;
    }

    /* lbl_8034AA44 is -1.0f; value_1C == -1 marks a hidden actor. */
    if ((root->flags_00 & 0x80) != 0 && target->value_1C >= lbl_8034AA44) {
        follower_place_beside_ship(target);
    }

    if (root->enabled_94 == 0 && root->enabled_12C == 0 && root->enabled_E0 == 0) {
        goto fallback;
    }

    if (!(target->value_1C > lbl_8034AA44)) {
        return;
    }

    saved = player_input_diverted;
    attachment_draw_root = root;
    player_input_diverted = 0;

    if (root->enabled_94 != 0) {
        ActorDrawAttachmentsChild* child = root->child_84;
        if (child != 0) {
            u32* flags = child->flags_2C;
            /* Bit 0x8 makes the draw call the attachment_node_draw_hook hook for this node. */
            *flags |= 8;
        }
    }
    if (root->enabled_12C != 0) {
        ActorDrawAttachmentsChild* child = root->child_8C;
        if (child != 0) {
            u32* flags = child->flags_2C;
            *flags |= 8;
        }
    }
    if (root->enabled_E0 != 0) {
        ActorDrawAttachmentsChild* child = root->child_88;
        if (child != 0) {
            u32* flags = child->flags_2C;
            *flags |= 8;
        }
    }

    /* Register the matrix-capture hook only for the target's draw. */
    frame_callbacks_add(attachment_node_draw_hook);
    player_object_draw(target);
    frame_callbacks_remove(attachment_node_draw_hook);

    if (root->enabled_94 != 0) {
        ActorDrawAttachmentsChild* child = root->child_84;
        if (child != 0) {
            u32* flags = child->flags_2C;
            /* Retail toggles the bit off; a bit set before the call also ends cleared. */
            *flags = *flags ^ 8;
        }
    }
    if (root->enabled_12C != 0) {
        ActorDrawAttachmentsChild* child = root->child_8C;
        if (child != 0) {
            u32* flags = child->flags_2C;
            *flags = *flags ^ 8;
        }
    }
    if (root->enabled_E0 != 0) {
        ActorDrawAttachmentsChild* child = root->child_88;
        if (child != 0) {
            u32* flags = child->flags_2C;
            *flags = *flags ^ 8;
        }
    }

    route_object_push_draw_context(target);
    /* Push the matrix stack; render_matrix_pop below pops it. */
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();

    if (root->enabled_94 != 0) {
        render_texture_select_list(root->value_D8);
        /* Load the captured slot matrix as the current matrix. */
        render_matrix_copy(0, root->matrix_98);
        model_draw_with_staged_command(target->id_176, root->payload_DC);
    }
    if (root->enabled_12C != 0) {
        render_texture_select_list(root->value_170);
        render_matrix_copy(0, root->matrix_130);
        model_draw_with_staged_command(target->id_176, root->payload_174);
    }
    if (root->enabled_E0 != 0) {
        render_texture_select_list(root->value_124);
        render_matrix_copy(0, root->matrix_E4);
        model_draw_with_staged_command(target->id_176, root->payload_128);
    }

    render_matrix_pop();
    draw_context_pop(0);

    player_input_diverted = saved;
    attachment_draw_root = 0;
    return;

    /* No slot enabled: plain draw with player_input_diverted zeroed (value_1C not tested). */
fallback:
    {
        void* fallback_saved = player_input_diverted;
        player_input_diverted = 0;
        player_object_draw(target);
        player_input_diverted = fallback_saved;
    }
}
