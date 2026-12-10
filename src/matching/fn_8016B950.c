typedef struct {
    char pad_0[0x20];
    float field_20;
    char pad_24[0xc];
    float field_30;
} Fn8016B950Child;

typedef struct {
    char pad_0[0x24];
    Fn8016B950Child *child;
} Fn8016B950State;

extern Fn8016B950State *altitude_panel_node;

/* Snaps the slide panel's spring: current (+0x30) and target (+0x20). */
void altitude_panel_snap_spring(float field_30, float field_20) {
    Fn8016B950State *state = altitude_panel_node;

    if (state != 0) {
        Fn8016B950Child *child = state->child;

        child->field_30 = field_30;
        child->field_20 = field_20;
    }
}
