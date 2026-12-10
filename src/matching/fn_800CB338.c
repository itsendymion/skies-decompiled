typedef unsigned char u8;
typedef struct Vec { float x,y,z; } Vec;
typedef struct Entry { Vec velocity; int countdown; } Entry;
typedef struct Owner {
    u8 pad[0x5C]; Vec velocity;
    u8 pad68[0x118]; int countdown;
    u8 pad184[0x78]; short count,field1FE,interval,duration,batch;
    u8 pad206[0x4E]; float scale;
    u8 pad258[4]; Entry *entries; Vec *positions;
} Owner;
extern int game_rand(void);
extern const float lbl_80349270,lbl_80349274;
extern void angle_pitch_and_yaw_of_vector(int *,const Vec *);
extern void rotation_scaled_fixed_vector(Vec *,const int *,int,float);
void particle_grid_move_and_release(Owner *owner)
{
    int rotation[3];
    Entry *cursor,*last;
    Vec *position;
    int remaining;
    Entry *first;
    int number;
    float scale;
    remaining=owner->count;
    cursor=owner->entries;
    position=owner->positions;
    if(remaining>0) {
        float x=owner->velocity.x,y=owner->velocity.y,z=owner->velocity.z;
        do {
            if(cursor->countdown!=0) break;
            remaining--;
            cursor++;
            position->x+=x;
            position->y+=y;
            position->z+=z;
            position++;
        } while(remaining>0);
        first=cursor;
        if(remaining>0) {
            last=cursor+(remaining-1);
            do {
                remaining--;
                position->x+=cursor->velocity.x;
                position->y+=cursor->velocity.y;
                position->z+=cursor->velocity.z;
                cursor++; position++;
            } while(remaining>0);
            last->countdown--;
            if(last->countdown<=0) owner->count--;
        }
        owner->countdown--;
        if(owner->countdown<=0) {
            number=(int)(owner->batch*(lbl_80349270*game_rand()));
            number++;
            do {
                /* Retail walks backward and dereferences only slots at or above the base. */
                first--;
                if(owner->entries<=first) {
                    first->countdown=(int)(owner->duration*(lbl_80349270*game_rand()));
                    scale=owner->scale*(lbl_80349270*game_rand());
                    angle_pitch_and_yaw_of_vector(rotation,&owner->velocity);
                    rotation_scaled_fixed_vector(&first->velocity,rotation,(int)(lbl_80349274*(lbl_80349270*game_rand())),scale);
                }
            } while(--number>0);
            owner->countdown=(int)(owner->interval*(lbl_80349270*game_rand()));
        }
    }
}
