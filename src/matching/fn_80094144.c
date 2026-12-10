typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    float x, y, z;
} Vec;
typedef struct {
    u8 pad[0x18];
    Vec *position;
} Query;
typedef struct {
    u8 pad[0xF0];
    Vec position;
    u8 padfc[0x2C];
    Query *query;
    u8 pad12c[0x9C];
    Vec probes[12];
} Camera;

extern void matrix_transform_point(Vec *, Vec *, int);
extern void vector_normalise(Vec *);
extern void collision_list_update_world(Query *);
extern void *collision_list_find_touching_mask(u16, Query *);
extern int angle_yaw_of_xz(float, float);

/* Non-zero test of the query hit, written as an explicit truth value: retail keeps the `hit | -hit` operand
   order of a source-level expression (CodeWarrior's own `!= 0` / `?:` lowering emits `-hit | hit`). */
static inline int collides(Query *query)
{
    u32 hit = (u32)collision_list_find_touching_mask(0x1800, query);

    return (hit | -hit) >> 31;
}

int camera_find_clear_heading(int heading, int step, Vec *target, Camera *camera)
{
    Vec delta;
    Vec side;
    int count;
    int mask;
    int bit;
    Vec *probe;
    Query *query;
    float x;
    float y;
    float z;
    int pair;

    delta.x = target->x - camera->position.x;
    delta.y = target->y - camera->position.y;
    delta.z = target->z - camera->position.z;
    if (step != 0)
        matrix_transform_point(&delta, &delta, step);
    side.x = delta.x;
    side.y = 0.0f;
    side.z = delta.z;
    delta.x *= 0.25f;
    delta.y *= 0.25f;
    delta.z *= 0.25f;
    vector_normalise(&side);
    matrix_transform_point(&side, &side, 0x4000);
    side.x *= 4.0f;
    side.z *= 4.0f;
    probe = camera->probes;
    count = 2;
    mask = 0;
    bit = 1;
    x = camera->position.x + delta.x;
    y = camera->position.y + delta.y;
    z = camera->position.z + delta.z;
    query = camera->query;
    do {
        x += delta.x;
        y += delta.y;
        z += delta.z;
        probe[0].x = x + side.x;
        probe[0].y = y;
        probe[0].z = z + side.z;
        probe[3].x = x - side.x;
        probe[3].y = y;
        probe[3].z = z - side.z;
        query->position->x = probe[0].x;
        query->position->y = probe[0].y;
        query->position->z = probe[0].z;
        collision_list_update_world(query);
        if (collides(query))
            mask |= bit;
        query->position->x = probe[3].x;
        query->position->z = probe[3].z;
        collision_list_update_world(query);
        if (collides(query))
            mask |= bit << 1;
        count--;
        bit <<= 2;
        probe += 6;
    } while (count > 0);
    probe = camera->probes;
    pair = mask & 3;
    count = 2;
    do {
        if (pair == 1 || pair == 2) {
            float dx;
            float dz;
            if (pair == 2) {
                dx = camera->position.x - probe[0].x;
                dz = camera->position.z - probe[0].z;
            } else {
                dx = camera->position.x - probe[3].x;
                dz = camera->position.z - probe[3].z;
            }
            step = angle_yaw_of_xz(dx, dz);
            step = (int)(u16)(step + (0x8000 - (u16)heading)) - 0x8000;
            break;
        }
        mask >>= 2;
        probe += 6;
        count--;
        pair = mask & 3;
    } while (count > 0);
    return step;
}
