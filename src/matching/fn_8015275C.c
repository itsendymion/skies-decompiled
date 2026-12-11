typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix34 {
    float m[4][4];
} Matrix34;

typedef struct Rotation3 {
    int x;
    int y;
    int z;
} Rotation3;

typedef struct ShipCannonDisplayPoseModel {
    char pad0[0x38];
    Vec3 position;
    Rotation3 rotation;
} ShipCannonDisplayPoseModel;

typedef struct ShipCannonDisplayPoseEntry {
    char pad0[0x24];
    ShipCannonDisplayPoseModel *model;
} ShipCannonDisplayPoseEntry;

typedef struct ShipCannonDisplayPoseState {
    int active;
} ShipCannonDisplayPoseState;

typedef struct ShipCannonDisplayPoseSelf {
    char pad0[0x0C];
    Vec3 source;
    Vec3 input;
    char pad24[0x20];
    ShipCannonDisplayPoseEntry *entry;
    char pad48[0x24];
    ShipCannonDisplayPoseState *state;
} ShipCannonDisplayPoseSelf;

extern Vec3 ship_cannon_pose_zero;
extern Vec3 ship_cannon_pose_point;

extern void render_matrix_transform_point(void *matrix, Vec3 *in, Vec3 *out);
extern void render_matrix_copy(Matrix34 *out, void *matrix);
extern void render_matrix_clear_translation(Matrix34 *matrix);
extern void direction_to_masked_rotation(Rotation3 *out, Vec3 *vector);
extern void ship_display_control_run_emitter(ShipCannonDisplayPoseState *state);

void ship_cannon_display_pose(ShipCannonDisplayPoseSelf *self, void *matrix) {
    Vec3 in = ship_cannon_pose_point;
    Vec3 out = ship_cannon_pose_zero;
    Rotation3 rotation;
    Matrix34 localMatrix;

    render_matrix_transform_point(matrix, &self->source, &self->input);
    if (self->entry != 0) {
        self->entry->model->position.x = self->input.x;
        self->entry->model->position.y = self->input.y;
        self->entry->model->position.z = self->input.z;

        render_matrix_copy(&localMatrix, matrix);
        render_matrix_clear_translation(&localMatrix);
        render_matrix_transform_point(&localMatrix, &in, &out);

        out.x = -out.x;
        out.y = -out.y;
        out.z = -out.z;
        direction_to_masked_rotation(&rotation, &out);
        self->entry->model->rotation.x = rotation.x;
        self->entry->model->rotation.y = rotation.y;
        self->entry->model->rotation.z = rotation.z;
    }

    if (self->state->active != 0) {
        ship_display_control_run_emitter(self->state);
    }
}
