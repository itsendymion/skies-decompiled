typedef struct {
    char pad_0[0x20];
    float field_20;
    char pad_24[0xc];
    float field_30;
} AltitudePanelSnapSpringChild;

typedef struct {
    char pad_0[0x24];
    AltitudePanelSnapSpringChild *child;
} AltitudePanelSnapSpringState;

extern AltitudePanelSnapSpringState *altitude_panel_node;

/* Snaps the slide panel's spring: current (+0x30) and target (+0x20). */
void altitude_panel_snap_spring(float field_30, float field_20) {
    AltitudePanelSnapSpringState *state = altitude_panel_node;

    if (state != 0) {
        AltitudePanelSnapSpringChild *child = state->child;

        child->field_30 = field_30;
        child->field_20 = field_20;
    }
}
