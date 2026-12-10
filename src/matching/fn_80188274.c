typedef struct Item { short x,y; float scale,depth; signed char kind; } Item;
typedef struct State { float first,scale; void *arg8,*argC; float a,b,offset,amount; } State;
typedef struct Resource { char pad[0x14]; float x,y; } Resource;
extern void *field_menu_sprites3,*field_menu_sprites2;
extern Resource *sprite_file_find_group(void *, int);
extern void sprite_group_draw_quads_state2_default(Resource *,float,float,float,float,void *,void *,int);
extern void sprite_group_emit_menu_fourth(Resource *,float,float,float,float,void *,void *);
void command_row_draw_slot_marker(Item *item, State *state)
{
    short x=item->x, y=item->y;
    float scale, depth;
    Resource *back,*front;
    depth=item->depth;
    scale=item->scale;
    /* The caller supplies the six menu slots, 0 through 5. */
    switch (item->kind) {
    case 0:
        back = sprite_file_find_group(field_menu_sprites3,0x2B);
        front = sprite_file_find_group(field_menu_sprites2,0x34);
        break;
    case 1:
        back = sprite_file_find_group(field_menu_sprites3,0x2C);
        front = sprite_file_find_group(field_menu_sprites2,0x35);
        break;
    case 2:
        back = sprite_file_find_group(field_menu_sprites3,0x2E);
        front = sprite_file_find_group(field_menu_sprites2,0x37);
        break;
    case 3:
        back = sprite_file_find_group(field_menu_sprites3,0x2D);
        front = sprite_file_find_group(field_menu_sprites2,0x36);
        break;
    case 4:
        back = sprite_file_find_group(field_menu_sprites3,0x2F);
        front = sprite_file_find_group(field_menu_sprites2,0x38);
        break;
    case 5:
        back = sprite_file_find_group(field_menu_sprites3,0x30);
        front = sprite_file_find_group(field_menu_sprites2,0x39);
        break;
    }
    front->x=x+28;
    front->y=y+6;
    sprite_group_draw_quads_state2_default(front,depth,state->scale,scale,state->offset+state->amount,state->argC,state->arg8,1);
    back->x=x+30;
    back->y=y+30;
    sprite_group_emit_menu_fourth(back,depth,state->scale,scale,state->offset+state->amount,state->argC,state->arg8);
}
