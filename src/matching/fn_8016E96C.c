typedef unsigned int u32;
typedef struct Pair { float first_00; float second_04; } Pair;
typedef struct State { float f00,f04; u32 f08,f0C; float f10,f14,f18,f1C; u32* p20; Pair* p24; char x28[4]; u32* p2C; Pair* p30; char x34[4]; u32* p38; Pair* p3C; char x40[4]; u32 f44; } State;
extern const float lbl_8034ACA8,lbl_8034ACAC,lbl_8034ACCC,lbl_8034ACD0,lbl_8034ACD4;
extern void *field_menu_sprites0,*field_menu_sprites2,*field_menu_sprites3;
extern u32 sprite_file_find_group(void*,int); extern void menu_draw_state_allocate_layers(State*,int,int,int);
void label_node_setup_style2(State* s) {
 s->f00=lbl_8034ACCC; s->f04=lbl_8034ACA8; s->f10=lbl_8034ACAC; s->f14=lbl_8034ACA8; s->f18=lbl_8034ACAC; s->f1C=lbl_8034ACA8; s->f08=0; s->f0C=0;
 menu_draw_state_allocate_layers(s,1,1,1);
 *s->p20=sprite_file_find_group(field_menu_sprites2,7); s->p24->first_00=lbl_8034ACA8; s->p24->second_04=lbl_8034ACA8;
 *s->p2C=sprite_file_find_group(field_menu_sprites0,1); s->p30->first_00=lbl_8034ACA8; s->p30->second_04=lbl_8034ACA8;
 *s->p38=sprite_file_find_group(field_menu_sprites3,0); s->p3C->first_00=lbl_8034ACD0; s->p3C->second_04=lbl_8034ACD4;
 s->f44=sprite_file_find_group(field_menu_sprites2,1);
}
