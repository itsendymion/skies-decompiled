#include "msl_sqrtf.h"
typedef struct Vec3 { float x,y,z; } Vec3;
typedef struct Sphere { Vec3 center; float radius; } Sphere;
typedef struct FaceTable { int index[6][4]; } FaceTable;
typedef struct EdgeCycle { int index[5]; } EdgeCycle;
typedef struct BoxTopology { FaceTable faces, adjacent; EdgeCycle cycle; } BoxTopology;
/* Six box faces, their neighboring faces, and the closed four-edge walk. */
static const BoxTopology box_topology={
    {{{0,1,2,3},{4,7,6,5},{0,3,7,4},{2,1,5,6},{0,4,5,1},{3,2,6,7}}},
    {{{4,3,5,2},{2,5,3,4},{0,5,1,4},{0,4,1,5},{2,1,3,0},{0,3,1,2}}},
    {{0,1,2,3,0}}
};

extern void geometry_bounds_of_eight_points(const Vec3 *, Vec3 *, Vec3 *);
extern void geometry_bounds_of_sphere(const Sphere *, Vec3 *, Vec3 *);
extern int geometry_boxes_overlap_aligned(const Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *);
extern const float lbl_8034D000, lbl_8034D004;
#pragma fp_contract on
#define COPY(d,a) do { (d).x=(a).x; (d).y=(a).y; (d).z=(a).z; } while (0)
#define DOT(a,b) ((a).x*(b).x+(a).y*(b).y+(a).z*(b).z)
#define SUB(d,a,b) do { (d).x=(a).x-(b).x; (d).y=(a).y-(b).y; (d).z=(a).z-(b).z; } while (0)
#define SCALE(d,a,s) do { (d).x=(a).x*(s); (d).y=(a).y*(s); (d).z=(a).z*(s); } while (0)
#define SAME(a,b) ((float)__fabs((a).x-(b).x)<=lbl_8034D004 && (float)__fabs((a).y-(b).y)<=lbl_8034D004 && (float)__fabs((a).z-(b).z)<=lbl_8034D004)
static inline float vector_length_squared(float x, float y, float z)
{
    float length=x*x+y*y+z*z;
    return length;
}

int geometry_box_sphere_intersect(const Vec3 *points, const Sphere *sphere)
{
    /* Face tables share a view; the edge walk is copied inside the face test. */
    const BoxTopology *topology=&box_topology;
    const EdgeCycle *cycle_source=&box_topology.cycle;
    Vec3 box_min, box_max, sphere_min, sphere_max;
    geometry_bounds_of_eight_points(points,&box_min,&box_max);
    geometry_bounds_of_sphere(sphere,&sphere_min,&sphere_max);
    if (geometry_boxes_overlap_aligned(&box_min,&box_max,&sphere_min,&sphere_max)) {
        FaceTable faces=topology->faces;
        Vec3 normals[6];
        FaceTable adjacent=topology->adjacent;
        int all_inside=1;
        int face;
        for (face=0;face<6;face++) {
            const Vec3 *a=&points[faces.index[face][0]];
            const Vec3 *c=&points[faces.index[face][2]];
            const Vec3 *b=&points[faces.index[face][1]];
            Vec3 *n=&normals[face];
            float inverse;
            n->x=-((b->y-a->y)*(c->z-a->z)-(b->z-a->z)*(c->y-a->y));
            n->y=-((b->z-a->z)*(c->x-a->x)-(b->x-a->x)*(c->z-a->z));
            n->z=-((b->x-a->x)*(c->y-a->y)-(b->y-a->y)*(c->x-a->x));
            inverse=lbl_8034D000/sqrtf(n->x*n->x+n->y*n->y+n->z*n->z);
            n->x*=inverse;
            n->y*=inverse;
            n->z*=inverse;
        }
        for (face=0;face<6;face++) {
            const Vec3 *normal=&normals[face];
            Vec3 point;
            float plane_constant, parameter;
            Vec3 projected;
            Vec3 plane_offset;
            float plane_distance;
            float center_x, center_y, center_z;
            int face_valid=1, edge;
            COPY(point,points[faces.index[face][0]]);
            center_x=sphere->center.x;
            center_y=sphere->center.y;
            center_z=sphere->center.z;
            plane_constant=-DOT(*normal,point);
            parameter=-(plane_constant+(center_x*normal->x+center_y*normal->y+center_z*normal->z))/DOT(*normal,*normal);
            projected.x=parameter*normal->x+center_x;
            projected.y=parameter*normal->y+center_y;
            projected.z=parameter*normal->z+center_z;
            plane_offset.x=(projected.x-center_x)*(projected.x-center_x);
            plane_offset.y=(projected.y-center_y)*(projected.y-center_y);
            plane_offset.z=(projected.z-center_z)*(projected.z-center_z);
            plane_distance=sqrtf(plane_offset.x+plane_offset.y+plane_offset.z);
            for (edge=0;edge<4;edge++) {
                EdgeCycle cycle=*cycle_source;
                int first=cycle.index[edge];
                float start_y, start_x, start_z;
                float end_x, end_y, end_z;
                Vec3 direction, from_start, closest;
                float dx, dy, dz;
                float t, inverse;
                start_y=points[faces.index[face][first]].y;
                start_x=points[faces.index[face][first]].x;
                start_z=points[faces.index[face][first]].z;
                end_x=points[faces.index[face][cycle.index[edge+1]]].x;
                end_y=points[faces.index[face][cycle.index[edge+1]]].y;
                end_z=points[faces.index[face][cycle.index[edge+1]]].z;
                from_start.x=projected.x-start_x;
                from_start.y=projected.y-start_y;
                from_start.z=projected.z-start_z;
                direction.x=start_x-end_x;
                direction.y=start_y-end_y;
                direction.z=start_z-end_z;
                t=DOT(direction,from_start)/DOT(direction,direction);
                closest.x=direction.x*t+start_x;
                closest.y=direction.y*t+start_y;
                closest.z=direction.z*t+start_z;
                dx=closest.x-projected.x;
                dy=closest.y-projected.y;
                dz=closest.z-projected.z;
                inverse=lbl_8034D000/sqrtf(vector_length_squared(dx,dy,dz));
                dx*=inverse;
                dy*=inverse;
                dz*=inverse;
                if (((float)__fabs(normals[adjacent.index[face][first]].x-dx)<=lbl_8034D004 && (float)__fabs(normals[adjacent.index[face][first]].y-dy)<=lbl_8034D004 && (float)__fabs(normals[adjacent.index[face][first]].z-dz)<=lbl_8034D004) && sphere->radius>=plane_distance) {
                    face_valid &= 1; /* retail 0x8028F23C: clrlwi r29,r29,31 */
                } else if (plane_distance<=sphere->radius) {
                    float x2, y2, z2;
                    x2=(projected.x-closest.x)*(projected.x-closest.x);
                    y2=(projected.y-closest.y)*(projected.y-closest.y);
                    z2=(projected.z-closest.z)*(projected.z-closest.z);
                    if (x2+y2+z2 <= sphere->radius*sphere->radius-plane_distance*plane_distance) {
                        face_valid &= 1; /* retail 0x8028F284: clrlwi r29,r29,31 */
                    } else {
                        face_valid = 0;
                    }
                } else {
                    face_valid=0;
                }
            }
            if (face_valid) return 1;
            {
                Vec3 delta;
                float inverse;
                SUB(delta,projected,sphere->center);
                inverse=lbl_8034D000/sqrtf(DOT(delta,delta));
                SCALE(delta,delta,inverse);
                if (SAME(normals[face],delta)) {
                    all_inside &= 1; /* retail 0x8028F38C: clrlwi r12,r12,31 */
                } else {
                    all_inside = 0;
                }
            }
        }
        if (all_inside) return 1;
    }
    return 0;
}
#pragma fp_contract reset
