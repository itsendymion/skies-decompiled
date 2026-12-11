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

typedef struct ShipTimedAttachmentUpdateModel {
    char pad0[0x38];
    float posX;
    float posY;
    float posZ;
    int rotX;
    int rotY;
    int rotZ;
} ShipTimedAttachmentUpdateModel;

typedef struct ShipTimedAttachmentUpdateEntry {
    char pad0[0x24];
    ShipTimedAttachmentUpdateModel *model;
} ShipTimedAttachmentUpdateEntry;

typedef struct ShipTimedAttachmentUpdateState {
    char pad0[0x4];
    void *handle;
    int timer;
    ShipTimedAttachmentUpdateEntry *entry;
} ShipTimedAttachmentUpdateState;

extern Vec3 ship_attachment_offset;
extern Vec3 ship_attachment_zero;

extern void script_request_queue(void *handle);
extern void render_matrix_transform_point(void *matrix, Vec3 *in, Vec3 *out);
extern void render_matrix_copy(Matrix34 *out, void *matrix);
extern void render_matrix_clear_translation(Matrix34 *matrix);
extern void direction_to_masked_rotation(Rotation3 *out, Vec3 *vector);

/* Per-frame update of a timed attachment: counts the timer down, places the
 * attached model at matrix * (0, 0, 0.1) facing back along the matrix's +Z axis,
 * and ends the attachment (script_request_queue) when the timer expires. */
void ship_timed_attachment_update(ShipTimedAttachmentUpdateState *self, void *matrix) {
    /* ship_attachment_offset = (0, 0, 0.1f); ship_attachment_zero = zeros */
    Vec3 in = ship_attachment_offset;
    Vec3 out = ship_attachment_zero;
    Rotation3 rotation;
    Matrix34 localMatrix;
    ShipTimedAttachmentUpdateEntry *entry = self->entry;

    if (entry != 0 && entry->model != 0 && self->timer != 0) {
        self->timer--;
        if (self->timer == 0) {
            self->entry = 0;
            script_request_queue(self->handle);
        } else {
            render_matrix_transform_point(matrix, &in, &out);
            self->entry->model->posX = out.x;
            self->entry->model->posY = out.y;
            self->entry->model->posZ = out.z;

            render_matrix_copy(&localMatrix, matrix);
            /* copy of the matrix with its translation cleared: rotation only */
            render_matrix_clear_translation(&localMatrix);
            render_matrix_transform_point(&localMatrix, &in, &out);

            out.x = -out.x;
            out.y = -out.y;
            out.z = -out.z;
            direction_to_masked_rotation(&rotation, &out);
            self->entry->model->rotX = rotation.x;
            self->entry->model->rotY = rotation.y;
            self->entry->model->rotZ = rotation.z;
        }
    }
}
