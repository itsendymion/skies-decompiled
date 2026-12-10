typedef unsigned short u16;
typedef unsigned int u32;

extern int motion_has_visibility;
extern u16 motion_node_visibility;

void motion_apply_visibility(u32 *flags) {
    if (motion_has_visibility == 0) {
        return;
    }

    if ((motion_node_visibility & 1) != 0) {
        *flags |= 8;
        return;
    }

    *flags &= ~8u;
}
