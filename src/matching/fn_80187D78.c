typedef unsigned int u32; typedef struct Pair { float a,b; } Pair;
typedef struct State { float f00,f04; u32 f08,f0C; float f10,f14,f18,f1C; u32* p20; Pair* p24; char x28[4]; u32* p2C; Pair* p30; char x34[4]; u32* p38; Pair* p3C; char x40[4]; u32 f44; } State;
extern const float lbl_8034B2C4,lbl_8034B2D8,lbl_8034B2DC,lbl_8034B2E0;
extern void *field_menu_sprites0,*field_menu_sprites2,*field_menu_sprites3; extern u32 sprite_file_find_group(void*,int); extern void menu_draw_state_allocate_layers(State*,int,int,int);
void command_row_setup_three_layer_state(State* s,float value) {
 s->f00=lbl_8034B2D8; s->f04=lbl_8034B2DC; s->f10=value; s->f14=lbl_8034B2DC; s->f18=lbl_8034B2C4; s->f1C=lbl_8034B2DC; s->f08=0; s->f0C=0; menu_draw_state_allocate_layers(s,1,1,1);
 *s->p20=sprite_file_find_group(field_menu_sprites2,0x2A); s->p24->a=lbl_8034B2DC; s->p24->b=lbl_8034B2DC;
 *s->p2C=sprite_file_find_group(field_menu_sprites0,5); s->p30->a=lbl_8034B2DC; s->p30->b=lbl_8034B2DC;
 *s->p38=sprite_file_find_group(field_menu_sprites3,0x37); s->p3C->a=lbl_8034B2E0; s->p3C->b=lbl_8034B2E0;
 s->f44=sprite_file_find_group(field_menu_sprites2,0x28);
}
