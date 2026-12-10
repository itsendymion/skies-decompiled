#include "msl_sqrtf.h"
typedef struct Vec3 { float x,y,z; } Vec3;
typedef struct Capsule { Vec3 start, end; float radius; } Capsule;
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
extern void geometry_bounds_of_capsule(const Capsule *, Vec3 *, Vec3 *);
extern int geometry_boxes_overlap_aligned(const Vec3 *, const Vec3 *, const Vec3 *, const Vec3 *);
extern float geometry_points_distance(const Vec3 *, const Vec3 *);
#pragma fp_contract on
#define COPY(d,a) do { (d).x=(a).x; (d).y=(a).y; (d).z=(a).z; } while (0)
#define DOT(a,b) ((a).x*(b).x+(a).y*(b).y+(a).z*(b).z)
#define SUB(d,a,b) do { (d).x=(a).x-(b).x; (d).y=(a).y-(b).y; (d).z=(a).z-(b).z; } while (0)
#define SCALE(d,a,s) do { (d).x=(a).x*(s); (d).y=(a).y*(s); (d).z=(a).z*(s); } while (0)
#define SAME(a,b) ((float)__fabs((a).x-(b).x)<=0.025f && (float)__fabs((a).y-(b).y)<=0.025f && (float)__fabs((a).z-(b).z)<=0.025f)
/* Distance between two points from separately rounded component squares. */
#define DISTANCE(result,offset,p,q) do { (offset).x=((p).x-(q).x)*((p).x-(q).x); (offset).y=((p).y-(q).y)*((p).y-(q).y); (offset).z=((p).z-(q).z)*((p).z-(q).z); (result)=sqrtf((offset).x+(offset).y+(offset).z); } while (0)

int geometry_box_capsule_intersect(const Vec3 *points, const Capsule *capsule)
{
    const EdgeCycle *cycle_source=&box_topology.cycle;
    const BoxTopology *topology=&box_topology;
    Vec3 box_min, box_max, capsule_min, capsule_max;
    geometry_bounds_of_eight_points(points,&box_min,&box_max);
    geometry_bounds_of_capsule(capsule,&capsule_min,&capsule_max);
    if (geometry_boxes_overlap_aligned(&box_min,&box_max,&capsule_min,&capsule_max)) {
        FaceTable faces=topology->faces;
        Vec3 normals[6];
        FaceTable adjacent=topology->adjacent;
        int start_outside=1, end_outside=1;
        int start_near=0, end_near=0, start_aligned=0, end_aligned=0;
        float start_sum=0.0f, end_sum=0.0f;
        float length;
        Vec3 axis;
        float inverse;
        int face;
        length=geometry_points_distance(&capsule->start,&capsule->end);
        SUB(axis,capsule->end,capsule->start);
        inverse=1.0f/sqrtf(DOT(axis,axis));
        SCALE(axis,axis,inverse);
        for (face=0;face<6;face++) {
            const Vec3 *a=&points[faces.index[face][0]];
            const Vec3 *c=&points[faces.index[face][2]];
            const Vec3 *b=&points[faces.index[face][1]];
            Vec3 *n=&normals[face];
            float inverse;
            n->x=-((b->y-a->y)*(c->z-a->z)-(b->z-a->z)*(c->y-a->y));
            n->y=-((b->z-a->z)*(c->x-a->x)-(b->x-a->x)*(c->z-a->z));
            n->z=-((b->x-a->x)*(c->y-a->y)-(b->y-a->y)*(c->x-a->x));
            inverse=1.0f/sqrtf(n->x*n->x+n->y*n->y+n->z*n->z);
            n->x*=inverse;
            n->y*=inverse;
            n->z*=inverse;
        }
        for (face=0;face<6;face++) {
            const Vec3 *normal=&normals[face];
            double magnitude;
            int face_valid=1, inside_hits=0, end_hits=0, aligned_edges=0;
            magnitude=__fabs(DOT(axis,*normal));
            if ((float)magnitude>0.025f) {
                Vec3 point;
                float plane_constant, parameter;
                Vec3 hit;
                Vec3 start_offset, end_offset;
                float start_distance, end_distance;
                float start_x, start_y, start_z;
                double error;
                float length_error;
                int edge;
                COPY(point,points[faces.index[face][0]]);
                start_x=capsule->start.x;
                start_y=capsule->start.y;
                start_z=capsule->start.z;
                plane_constant=-DOT(*normal,point);
                parameter=-(plane_constant+(start_x*normal->x+start_y*normal->y+start_z*normal->z))/DOT(axis,*normal);
                hit.x=axis.x*parameter+start_x;
                hit.y=axis.y*parameter+start_y;
                hit.z=axis.z*parameter+start_z;
                start_offset.x=(hit.x-start_x)*(hit.x-start_x);
                start_offset.y=(hit.y-start_y)*(hit.y-start_y);
                start_offset.z=(hit.z-start_z)*(hit.z-start_z);
                start_distance=sqrtf(start_offset.x+start_offset.y+start_offset.z);
                DISTANCE(end_distance,end_offset,hit,capsule->end);
                error=__fabs(start_distance+end_distance-length);
                length_error=(float)error;
                for (edge=0;edge<4;edge++) {
                    EdgeCycle cycle=*cycle_source;
                    int first=cycle.index[edge];
                    int next=cycle.index[edge+1];
                    float start_y, start_x, start_z;
                    float end_x, end_y, end_z;
                    Vec3 direction, from_start, closest;
                    float dx, dy, dz;
                    float t, inverse;
                    float error_x, error_y, error_z;
                    start_y=points[faces.index[face][first]].y;
                    start_x=points[faces.index[face][first]].x;
                    start_z=points[faces.index[face][first]].z;
                    end_x=points[faces.index[face][next]].x;
                    end_y=points[faces.index[face][next]].y;
                    end_z=points[faces.index[face][next]].z;
                    from_start.x=hit.x-start_x;
                    from_start.y=hit.y-start_y;
                    from_start.z=hit.z-start_z;
                    direction.x=start_x-end_x;
                    direction.y=start_y-end_y;
                    direction.z=start_z-end_z;
                    t=DOT(direction,from_start)/DOT(direction,direction);
                    closest.x=direction.x*t+start_x;
                    closest.y=direction.y*t+start_y;
                    closest.z=direction.z*t+start_z;
                    dx=closest.x-hit.x;
                    dy=closest.y-hit.y;
                    dz=closest.z-hit.z;
                    inverse=1.0f/sqrtf(dx*dx+dy*dy+dz*dz);
                    dx*=inverse;
                    dy*=inverse;
                    dz*=inverse;
                    error_x=(float)__fabs(normals[adjacent.index[face][first]].x-dx);
                    error_y=(float)__fabs(normals[adjacent.index[face][first]].y-dy);
                    error_z=(float)__fabs(normals[adjacent.index[face][first]].z-dz);
                    if (error_x<=0.025f && error_y<=0.025f && error_z<=0.025f
                        && (start_distance<=capsule->radius || end_distance<=capsule->radius || length_error<=0.025f)) {
                        face_valid &= 1; /* retail 0x8028E418: clrlwi r4,r4,31 */
                        aligned_edges++;
                    } else {
                        float start_gap, end_gap, edge_length, near, reach;
                        Vec3 start_offset, end_offset, edge_offset;
                        face_valid=0;
                        DISTANCE(start_gap,start_offset,points[faces.index[face][first]],closest);
                        DISTANCE(end_gap,end_offset,points[faces.index[face][next]],closest);
                        {
                            const Vec3 *end_point=&points[faces.index[face][next]];
                            const Vec3 *start_point=&points[faces.index[face][first]];
                            DISTANCE(edge_length,edge_offset,*start_point,*end_point);
                        }
                        near=start_distance<end_distance ? start_distance : end_distance;
                        reach=sqrtf(capsule->radius*capsule->radius-near*near);
                        if (edge_length+0.025f>=start_gap+end_gap-0.025f) {
                            Vec3 hit_offset;
                            float hit_gap;
                            DISTANCE(hit_gap,hit_offset,hit,closest);
                            if (hit_gap<reach) inside_hits++;
                        } else {
                            Vec3 start_offset, end_offset;
                            float start_reach, end_reach;
                            DISTANCE(start_reach,start_offset,points[faces.index[face][first]],hit);
                            DISTANCE(end_reach,end_offset,points[faces.index[face][next]],hit);
                            if (reach>=start_reach || reach>=end_reach) end_hits++;
                        }
                    }
                }
                if (face_valid || inside_hits+aligned_edges==4 || end_hits+aligned_edges==4) return 1;
            }
            {
                Vec3 point;
                float plane_constant;
                float start_parameter, end_parameter;
                Vec3 start_projected, end_projected;
                Vec3 start_delta, end_delta;
                float start_inverse, end_inverse;
                float gap;
                Vec3 start_offset, end_offset;
                COPY(point,points[faces.index[face][0]]);
                plane_constant=-DOT(*normal,point);
                start_parameter=-(plane_constant+DOT(capsule->start,*normal))/DOT(*normal,*normal);
                end_parameter=-(plane_constant+DOT(capsule->end,*normal))/DOT(*normal,*normal);
                start_projected.x=start_parameter*normal->x+capsule->start.x;
                start_projected.y=start_parameter*normal->y+capsule->start.y;
                start_projected.z=start_parameter*normal->z+capsule->start.z;
                end_projected.x=end_parameter*normal->x+capsule->end.x;
                end_projected.y=end_parameter*normal->y+capsule->end.y;
                end_projected.z=end_parameter*normal->z+capsule->end.z;
                SUB(start_delta,start_projected,capsule->start);
                start_inverse=1.0f/sqrtf(DOT(start_delta,start_delta));
                SCALE(start_delta,start_delta,start_inverse);
                SUB(end_delta,end_projected,capsule->end);
                end_inverse=1.0f/sqrtf(DOT(end_delta,end_delta));
                SCALE(end_delta,end_delta,end_inverse);
                if (SAME(*normal,start_delta)) {
                    start_outside &= 1; /* retail 0x8028EA70: clrlwi r30,r30,31 */
                    start_aligned++;
                } else {
                    start_outside=0;
                    DISTANCE(gap,start_offset,capsule->start,start_projected);
                    if (gap<=capsule->radius) start_near++;
                    start_sum+=gap;
                }
                if (SAME(*normal,end_delta)) {
                    end_outside &= 1; /* retail 0x8028EB70: clrlwi r29,r29,31 */
                    end_aligned++;
                } else {
                    end_outside=0;
                    DISTANCE(gap,end_offset,capsule->end,end_projected);
                    if (gap<=capsule->radius) end_near++;
                    end_sum+=gap;
                }
            }
        }
        if (start_outside || end_outside || start_near+start_aligned==6 || end_near+end_aligned==6) {
            if (start_near==2 && start_sum*start_sum<2.0f*capsule->radius*capsule->radius) return 1;
            if (end_near==2 && end_sum*end_sum<2.0f*capsule->radius*capsule->radius) return 1;
            if (start_near<2 || end_near<2) return 1;
        }
    }
    return 0;
}
#pragma fp_contract reset
