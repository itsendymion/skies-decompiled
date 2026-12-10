typedef unsigned int u32;
typedef unsigned short u16;
typedef struct GridDesc {float origin_x,origin_y,scale_x,scale_y,wrap_x,wrap_y;} GridDesc;
extern GridDesc worldmap_cell_grids[3];
extern u16 worldmap_zoom1_reveal_mask[12];
extern u32 event_flag_bits[];
extern void world_map_grid_cell_at(int *output,GridDesc *desc,float x,float y);
static inline void mark(int x,int y)
{
    u32 bit;
    if((u32)x<14 && (u32)y<12){bit=x+14*y+0x520;event_flag_bits[bit/32]|=1U<<(bit%32);}
}
static inline void masked_mark(int x,int y)
{
    /* Caller permits only grid0->grid1 here; all sampled coordinates fit. */
    if(worldmap_zoom1_reveal_mask[y] & (1U<<x))mark(x,y);
}
static inline int selected(u32 *bits,int index)
{return (bits[index/32] & (1U<<(index%32)))!=0;}
void world_map_transfer_explored_cells(u32 target,int source,u32 *bits)
{
    int i;
    GridDesc *to;
    GridDesc *from;
    float dx;
    float dy;
    int center[2];
    int corner[2];
    float x;
    float right;
    float top;
    float bottom;

    from=&worldmap_cell_grids[source];
    to=&worldmap_cell_grids[target];
    dx=from->scale_x/8.0f;
    dy=from->scale_y/8.0f;
    i=0;
    if(target==1){
        for(;i<168;i++)if(selected(bits,i)){
            float col;
            float row;
            float y;

            col=i%14;row=i/14;
            x=from->origin_x+(0.5f+col)*from->scale_x;
            y=from->origin_y+(0.5f+row)*from->scale_y;
            world_map_grid_cell_at(center,to,x,y);masked_mark(center[0],center[1]);
            right=x+dx;top=y+dy;
            world_map_grid_cell_at(corner,to,right,top);
            if(((u32)corner[0]<14 && (u32)corner[1]<12 && center[0]!=corner[0]) || center[1]!=corner[1])masked_mark(corner[0],corner[1]);
            x=x-dx;
            world_map_grid_cell_at(corner,to,x,top);
            if(((u32)corner[0]<14 && (u32)corner[1]<12 && center[0]!=corner[0]) || center[1]!=corner[1])masked_mark(corner[0],corner[1]);
            bottom=y-dy;
            world_map_grid_cell_at(corner,to,right,bottom);
            if(((u32)corner[0]<14 && (u32)corner[1]<12 && center[0]!=corner[0]) || center[1]!=corner[1])masked_mark(corner[0],corner[1]);
            world_map_grid_cell_at(corner,to,x,bottom);
            if(((u32)corner[0]<14 && (u32)corner[1]<12 && center[0]!=corner[0]) || center[1]!=corner[1])masked_mark(corner[0],corner[1]);
        }
    }else{
        for(;i<168;i++)if(selected(bits,i)){
            float col;
            float row;
            float y;
            col=i%14;row=i/14;
            x=from->origin_x+(0.5f+col)*from->scale_x;
            y=from->origin_y+(0.5f+row)*from->scale_y;
            world_map_grid_cell_at(center,to,x,y);mark(center[0],center[1]);
            right=x+dx;top=y+dy;
            world_map_grid_cell_at(corner,to,right,top);
            if(center[0]!=corner[0] || center[1]!=corner[1])mark(corner[0],corner[1]);
            x=x-dx;
            world_map_grid_cell_at(corner,to,x,top);
            if(center[0]!=corner[0] || center[1]!=corner[1])mark(corner[0],corner[1]);
            bottom=y-dy;
            world_map_grid_cell_at(corner,to,right,bottom);
            if(center[0]!=corner[0] || center[1]!=corner[1])mark(corner[0],corner[1]);
            world_map_grid_cell_at(corner,to,x,bottom);
            if(center[0]!=corner[0] || center[1]!=corner[1])mark(corner[0],corner[1]);
        }
    }
}
