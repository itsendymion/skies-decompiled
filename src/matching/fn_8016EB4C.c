typedef unsigned int u32;
typedef struct Pair { float first_00; float second_04; } Pair;
typedef struct State { float f00,f04; u32 f08,f0C; float f10,f14,f18,f1C; u32* p20; Pair* p24; char x28[4]; u32* p2C; Pair* p30; char x34[0x10]; u32 f44; } State;
extern const float lbl_8034ACA8,lbl_8034ACAC,lbl_8034ACCC;
extern void *field_menu_sprites0,*field_menu_sprites2,*field_menu_sprites3;
extern u32 sprite_file_find_group(void*,int); extern void menu_draw_state_allocate_layers(State*,int,int,int);
extern void menu_draw_state_set_layer_entry(State*,int,u32,int,int,int);
void label_node_setup_style0(State* s) {
 s->f00=lbl_8034ACCC; s->f04=lbl_8034ACA8; s->f10=lbl_8034ACAC; s->f14=lbl_8034ACA8; s->f18=lbl_8034ACAC; s->f1C=lbl_8034ACA8; s->f08=0; s->f0C=0;
 menu_draw_state_allocate_layers(s,1,1,1);
 menu_draw_state_set_layer_entry(s,0,sprite_file_find_group(field_menu_sprites3,0x36),0x10,0x1F,2);
 *s->p2C=sprite_file_find_group(field_menu_sprites0,2); s->p30->first_00=lbl_8034ACA8; s->p30->second_04=lbl_8034ACA8;
 *s->p20=sprite_file_find_group(field_menu_sprites2,0x0A); s->p24->first_00=lbl_8034ACA8; s->p24->second_04=lbl_8034ACA8;
 s->f44=sprite_file_find_group(field_menu_sprites2,1);
}
