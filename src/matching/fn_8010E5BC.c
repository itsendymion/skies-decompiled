/* The hull box and the three feet are this unit's initialised .data statics,
 * pooled through the unit's section base (retail ship_hull_points, 0x84 bytes;
 * alias ...data.0 -> ship_hull_points).  GC/1.3.2 addresses each foot as
 * `addi rN, rPool, 0x60/0x6C/0x78` and folds the offset-0 x field into the
 * pool base, the retail r26/r25/r24 shape; three separately referenced
 * statics are needed for CodeWarrior to pool them.  Contents are retail data
 * from a header generated from the local image by
 * config/GEAE8P/generated_data.json. */
#include "generated/ship_802E4CB0.h"

typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldShipGroundFeetVec {
    f32 x;
    f32 y;
    f32 z;
} FieldShipGroundFeetVec;

typedef struct FieldShipGroundFeetQuery {
    u32 word_00;
    u32 word_04;
    u32 word_08;
    u32 word_0C;
    u32 word_10;
    u32 word_14;
    u32 word_18;
    u32 word_1C;
    u32 word_20;
    u16 flags_24;
    u16 half_26;
    u32 word_28;
    u32 word_2C;
    u32 word_30;
} FieldShipGroundFeetQuery;

typedef struct FieldShipGroundFeetSelf {
    u8 pad_000[0x38];
    FieldShipGroundFeetVec position_38;
    u8 pad_044[4];
    s32 angle_48;
    u8 pad_04C[0x8C];
    FieldShipGroundFeetVec direction_D8;
    u8 pad_0E4[0xD4];
    FieldShipGroundFeetQuery *query_1B8;
} FieldShipGroundFeetSelf;

typedef struct FieldShipGroundFeetTable {
    u8 pad_00[0x60];
    FieldShipGroundFeetVec points_60[3];
} FieldShipGroundFeetTable;

static FieldShipGroundFeetVec ship_box[8] = SHIP_BOX;
static FieldShipGroundFeetVec foot_left = SHIP_FOOT_LEFT;
static FieldShipGroundFeetVec foot_right = SHIP_FOOT_RIGHT;
static FieldShipGroundFeetVec foot_rear = SHIP_FOOT_REAR;
extern s32 ship_feet_blocked[3];
extern s32 ship_feet_ground_hits[3];

extern void angle_pitch_and_yaw_of_vector(s32 *transform, const FieldShipGroundFeetVec *delta);
extern void rotation_scaled_fixed_vector(FieldShipGroundFeetVec *destination, const s32 *transform, s32 angle, f32 scale);
extern s32 ground_probe_segment(FieldShipGroundFeetVec *hit, FieldShipGroundFeetVec *start, FieldShipGroundFeetVec *end, void *query);
extern void geometry_three_point_normal(FieldShipGroundFeetVec *a, FieldShipGroundFeetVec *b, FieldShipGroundFeetVec *c, FieldShipGroundFeetVec *normal);
extern f32 vector_normalise(FieldShipGroundFeetVec *vector);

#pragma fp_contract on
static inline void probe(FieldShipGroundFeetSelf *self, FieldShipGroundFeetQuery *query, FieldShipGroundFeetVec *offset, FieldShipGroundFeetVec *start, FieldShipGroundFeetVec *end, FieldShipGroundFeetVec *hit, s32 *result, s32 *blocked)
{
    start->x = self->position_38.x + offset->x + 8.0f * self->direction_D8.x;
    start->y = self->position_38.y + offset->y + 8.0f * self->direction_D8.y;
    start->z = self->position_38.z + offset->z + 8.0f * self->direction_D8.z;
    end->x = start->x - 16.0f * self->direction_D8.x;
    end->y = start->y - 16.0f * self->direction_D8.y;
    end->z = start->z - 16.0f * self->direction_D8.z;
    *blocked = 0;
    *result = ground_probe_segment(hit, start, end, query);
    if (*result != 0 && (query->flags_24 & 0x4800) == 0x4800) {
        *blocked = 1;
        *result = 0;
    }
}

void field_ship_ground_feet(FieldShipGroundFeetSelf *self)
{
    FieldShipGroundFeetVec hits[3];
    FieldShipGroundFeetQuery query;
    FieldShipGroundFeetVec start;
    FieldShipGroundFeetVec end;
    s32 transform[3];

    query = *self->query_1B8;
    angle_pitch_and_yaw_of_vector(transform, &self->direction_D8);
    rotation_scaled_fixed_vector(&foot_left, transform, self->angle_48 + 0x1800, 4.0f);
    rotation_scaled_fixed_vector(&foot_right, transform, self->angle_48 - 0x1800, 4.0f);
    rotation_scaled_fixed_vector(&foot_rear, transform, self->angle_48 + 0x8000, 4.0f);
    probe(self, &query, &foot_left, &start, &end, &hits[0], &ship_feet_ground_hits[0], &ship_feet_blocked[0]);
    query = *self->query_1B8;
    probe(self, &query, &foot_right, &start, &end, &hits[1], &ship_feet_ground_hits[1], &ship_feet_blocked[1]);
    query = *self->query_1B8;
    probe(self, &query, &foot_rear, &start, &end, &hits[2], &ship_feet_ground_hits[2], &ship_feet_blocked[2]);
    if (ship_feet_ground_hits[0] != 0 && ship_feet_ground_hits[1] != 0 && ship_feet_ground_hits[2] != 0) {
        geometry_three_point_normal(&hits[0], &hits[1], &hits[2], &self->direction_D8);
        vector_normalise(&self->direction_D8);
        start.x = self->position_38.x + 8.0f * self->direction_D8.x;
        start.y = self->position_38.y + 8.0f * self->direction_D8.y;
        start.z = self->position_38.z + 8.0f * self->direction_D8.z;
        end.x = start.x - 16.0f * self->direction_D8.x;
        end.y = start.y - 16.0f * self->direction_D8.y;
        end.z = start.z - 16.0f * self->direction_D8.z;
        ground_probe_segment(&self->position_38, &start, &end, self->query_1B8);
    }
    if (ship_feet_ground_hits[0] == 0) {
        hits[0].x = self->position_38.x + foot_left.x;
        hits[0].y = self->position_38.y + foot_left.y;
        hits[0].z = self->position_38.z + foot_left.z;
    }
    if (ship_feet_ground_hits[1] == 0) {
        hits[1].x = self->position_38.x + foot_right.x;
        hits[1].y = self->position_38.y + foot_right.y;
        hits[1].z = self->position_38.z + foot_right.z;
    }
    if (ship_feet_ground_hits[2] == 0) {
        hits[2].x = self->position_38.x + foot_rear.x;
        hits[2].y = self->position_38.y + foot_rear.y;
        hits[2].z = self->position_38.z + foot_rear.z;
    }
    foot_left.x = hits[0].x;
    foot_left.y = hits[0].y;
    foot_left.z = hits[0].z;
    foot_right.x = hits[1].x;
    foot_right.y = hits[1].y;
    foot_right.z = hits[1].z;
    foot_rear.x = hits[2].x;
    foot_rear.y = hits[2].y;
    foot_rear.z = hits[2].z;
}
#pragma fp_contract reset
