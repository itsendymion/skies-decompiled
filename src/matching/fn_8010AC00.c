typedef unsigned char u8;
typedef struct Vec { float x, y, z;
} Vec;
typedef union Rotation { Vec vector; struct { int x, y, z; } angles;
} Rotation;
typedef struct Attachment { u8 pad[0x178]; int mode, id, index;
} Attachment;
typedef struct Pair { u8 pad[0x18]; Vec *position; void *field1C; Vec *rotation;
} Pair;
typedef struct Owner {
    u8 pad[0x38]; Vec position; Rotation rotation;
    Vec scale;
    u8 pad5C[0x58]; Vec offset;
    Rotation offset_rotation;
    u8 padCC[0x1C];
    void *animation;
    u8 padEC[0xA0];
    float frame;
    u8 pad190[0x2C];
    Pair *pair;
    u8 pad1C0[0x18];
    Attachment *attachment;
    u8 pad1DC[0x30];
    Rotation world_rotation;
    u8 pad218[0x34];
    Vec world_position;
} Owner;
extern Owner *actor_find_by_id(unsigned int id);
extern Owner *actor_script_target(Owner *root);
extern void actor_node_pose_sample(Owner *, int, Vec *, Rotation *);
extern unsigned short motion_sample_first_node(void *, Vec *, Rotation *, Vec *, float);
extern void render_matrix_push(void), light_bank1_to_view_space(void), light_bank2_to_view_space(void), render_matrix_pop(void);
extern void render_matrix_set_identity(int);
extern void render_matrix_current_translate(Vec *);
extern void render_matrix_current_rotate_euler(Rotation *, int);
extern void render_matrix_transform_point(int, Vec *, Vec *);
extern void render_matrix_rotate_yxz(int, int, int, int);
extern void matrix_rotation_angles_yxz(int, Rotation *);
extern void collision_list_update_world(Pair *);
static inline void copy_vector(Vec *to, const Vec *from)
{
    float y, x, z;

    x = from->x;
    y = from->y;
    z = from->z;
    to->z = z;
    to->y = y;
    to->x = x;
}

void attached_model_place(Owner *owner)
{
    Vec position, scale, saved_position;
    Rotation rotation;
    Vec saved_rotation;
    /* The snapshots are accessed through pointers, which keeps them on the stack. */
    Vec *saved_position_view = &saved_position;
    Vec *saved_rotation_view = &saved_rotation;
    Vec origin = {0.0f, 0.0f, 0.0f};
    Vec attachment_position;
    Rotation attachment_rotation;
    Attachment *attachment = owner->attachment;
    Owner *parent;
    unsigned short flags;

    copy_vector(saved_position_view, &owner->position);
    copy_vector(saved_rotation_view, &owner->rotation.vector);
    if (attachment->mode == 3) {
        parent = actor_script_target(actor_find_by_id((unsigned short)attachment->id));
        actor_node_pose_sample(parent, attachment->index, &attachment_position, &attachment_rotation);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        render_matrix_current_translate(&parent->position);
        render_matrix_current_rotate_euler(&parent->rotation, 0);
        render_matrix_current_translate(&parent->offset);
        render_matrix_current_rotate_euler(&parent->offset_rotation, 0);
        render_matrix_current_translate(&attachment_position);
        render_matrix_transform_point(0, &origin, &position);
        render_matrix_set_identity(0);
        render_matrix_rotate_yxz(0, parent->rotation.angles.x, parent->rotation.angles.y,
                    parent->rotation.angles.z);
        render_matrix_current_rotate_euler(&parent->offset_rotation, 0);
        render_matrix_current_rotate_euler(&attachment_rotation, 0);
        matrix_rotation_angles_yxz(0, &rotation);
        render_matrix_pop();
    } else {
        /* A null animation leaves position unsampled; retail still scales it
           */
        flags = 0;
        if (owner->animation) {
            flags = motion_sample_first_node(owner->animation, &position, &rotation, &scale, owner->frame);
        }
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_set_identity(0);
        position.x *= owner->scale.x;
        position.y *= owner->scale.y;
        position.z *= owner->scale.z;
        render_matrix_current_translate(&owner->world_position);
        render_matrix_current_rotate_euler(&owner->world_rotation, 0);
        if (flags & 1) {
            render_matrix_current_translate(&position);
        }
        if (flags & 2) {
            render_matrix_current_rotate_euler(&rotation, 0);
        }
        render_matrix_transform_point(0, &origin, &position);
        matrix_rotation_angles_yxz(0, &rotation);
        render_matrix_pop();
    }
    copy_vector(owner->pair->position, &position);
    copy_vector(owner->pair->rotation, &rotation.vector);
    collision_list_update_world(owner->pair);
    copy_vector(&owner->position, saved_position_view);
    copy_vector(&owner->rotation.vector, saved_rotation_view);
}
