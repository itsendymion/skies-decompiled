typedef int s32;
typedef unsigned char u8;

typedef struct AttachmentNodeDrawHookChild {
    u8 pad_00[0x2C];
    void* value_2C;
} AttachmentNodeDrawHookChild;

typedef struct AttachmentNodeDrawHookRoot {
    u8 pad_000[0x84];
    AttachmentNodeDrawHookChild* child_84;
    AttachmentNodeDrawHookChild* child_88;
    AttachmentNodeDrawHookChild* child_8C;
    u8 pad_90[0x04];
    s32 enabled_94;
    u8 matrix_98[0x48];
    s32 enabled_E0;
    u8 matrix_E4[0x48];
    s32 enabled_12C;
    u8 matrix_130[0x48];
} AttachmentNodeDrawHookRoot;

extern AttachmentNodeDrawHookRoot* attachment_draw_root;
extern void render_matrix_copy_current_out(void* matrix);

/*
 * Node-draw hook registered by actor_draw_attachments during the target's model draw:
 * when the drawn node is an enabled attachment slot's node, snapshots the
 * current 0x30-byte matrix into that slot's block (render_matrix_copy_current_out).
 */
void attachment_node_draw_hook(void* value) {
    AttachmentNodeDrawHookRoot* root = attachment_draw_root;
    AttachmentNodeDrawHookChild* child;

    if (root != 0) {
        child = root->child_8C;
        if (child != 0 && child->value_2C == value && root->enabled_12C != 0) {
            render_matrix_copy_current_out(root->matrix_130);
        }

        /* The later slots re-read attachment_draw_root but test the enable flags through root. */
        child = attachment_draw_root->child_88;
        if (child != 0 && child->value_2C == value && root->enabled_E0 != 0) {
            render_matrix_copy_current_out(root->matrix_E4);
        }

        child = attachment_draw_root->child_84;
        if (child != 0 && child->value_2C == value && root->enabled_94 != 0) {
            render_matrix_copy_current_out(root->matrix_98);
        }
    }
}
