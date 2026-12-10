typedef unsigned int u32; typedef struct Pair { float a,b; } Pair;
typedef struct State { float f00,f04; u32 f08,f0C; float f10,f14,f18,f1C; u32* p20; Pair* p24; char x28[4]; u32* p2C; Pair* p30; char x34[4]; u32* p38; Pair* p3C; char x40[4]; u32 f44; } State;
extern const float lbl_8034B288,lbl_8034B29C,lbl_8034B2A0,lbl_8034B2B4,lbl_8034B2B8;
extern void *field_menu_sprites0,*field_menu_sprites2,*field_menu_sprites3; extern u32 sprite_file_find_group(void*,int); extern void menu_draw_state_allocate_layers(State*,int,int,int);
void item_panel_setup_grouped_state(State* s) {
 s->f00=lbl_8034B2B4; s->f04=lbl_8034B288; s->f10=lbl_8034B29C; s->f14=lbl_8034B288; s->f18=lbl_8034B29C; s->f1C=lbl_8034B288; s->f08=0; s->f0C=0; menu_draw_state_allocate_layers(s,1,1,1);
 *s->p38=sprite_file_find_group(field_menu_sprites3,0x3F); s->p3C->a=lbl_8034B2A0; s->p3C->b=lbl_8034B2B8;
 *s->p20=sprite_file_find_group(field_menu_sprites2,0x55); s->p24->a=lbl_8034B288; s->p24->b=lbl_8034B288;
 *s->p2C=sprite_file_find_group(field_menu_sprites0,8); s->p30->a=lbl_8034B288; s->p30->b=lbl_8034B288;
 s->f44=sprite_file_find_group(field_menu_sprites2,0x52);
}
