typedef unsigned int u32;

typedef struct RadialMeshSetOutputValueChild {
    u32 flags_00;
    char pad_04[0x74];
    void* value_78;
} RadialMeshSetOutputValueChild;

typedef struct RadialMeshSetOutputValueRoot {
    char pad_000[0x268];
    RadialMeshSetOutputValueChild* child_268;
} RadialMeshSetOutputValueRoot;

/* Stores `value` at the child +0x78 of root +0x268 and sets its flag 0x200;
 * world_cell_dome_task passes 0xFF40D060. */
void radial_mesh_set_output_value(RadialMeshSetOutputValueRoot* root, void* value) {
    RadialMeshSetOutputValueChild* child = root->child_268;

    if (child != 0) {
        child->value_78 = value;
        child->flags_00 |= 0x200;
    }
}
