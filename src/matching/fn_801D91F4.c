extern const float lbl_8034BE5C,lbl_8034BE60;
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801D91F4Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Fn801D91F4Vec4;

typedef struct Fn801D91F4Record {
    u32 flags;
    Fn801D91F4Vec4 source;
    Fn801D91F4Vec4 target;
    Fn801D91F4Vec4 input;
    Fn801D91F4Vec4 current;
    u32 duration;
    u32 elapsed;
    s32 delay;
} Fn801D91F4Record;

typedef struct Fn801D91F4Controls {
    u8 flags_00;
    s8 selector;
    u8 ready_02;
    s8 field_03;
    s8 field_04;
    s8 state;
    s8 enabled[3];
    u8 mode_09;
    u8 mode_0A;
    u8 mode_0B;
    s32 field_0C;
    s16 selector_max;
    u16 selector_state;
} Fn801D91F4Controls;

typedef struct Fn801D91F4State {
    Fn801D91F4Controls controls;
    Fn801D91F4Record primary;
    Fn801D91F4Record records_a[3];
    Fn801D91F4Record records_b[3];
    u32 tick;
} Fn801D91F4State;

extern Fn801D91F4State *lbl_8034765C;
extern f32 lbl_80311DF0[3];

extern void stepped_values_start_four(void *record, u32 duration, s32 delay,
                        f32 start_x, f32 start_y, f32 start_z, f32 start_w,
                        f32 end_x, f32 end_y, f32 end_z, f32 end_w);
extern void stepped_values_start_one(void *record, u32 duration, s32 delay, f32 start, f32 end);
extern s32 memory_card_service_channel(void);

extern u32 *pad_record_table[];
extern int lbl_80347658;
extern int sound_effect_play(int,int,int);
int title_menu_input(void) {
    s16 i;
    if (memory_card_service_channel() == 1) {
        lbl_8034765C->controls.field_03 = 1;
        stepped_values_start_one(&lbl_8034765C->records_b[1], 1, 0, lbl_8034BE5C, lbl_8034BE5C);
        lbl_80311DF0[1] = lbl_8034BE5C;
        if (lbl_8034765C->controls.enabled[1] == 0) {
            lbl_8034765C->controls.selector = 1;
        }
        lbl_8034765C->controls.enabled[1] = 1;
    } else {
        lbl_8034765C->controls.field_03 = 0;
        lbl_8034765C->controls.enabled[1] = 0;
        stepped_values_start_one(&lbl_8034765C->records_b[1], 1, 0, lbl_8034BE60, lbl_8034BE60);
        lbl_80311DF0[1] = lbl_8034BE60;
    }

    lbl_8034765C->controls.state=-1;
    if(pad_record_table[0][2]&0x100) {
        lbl_80347658=sound_effect_play(1,1,2);
        switch(lbl_8034765C->controls.selector) {
        case 0:return lbl_8034765C->controls.selector;
        case 1:return lbl_8034765C->controls.selector;
        case 2:return lbl_8034765C->controls.selector;
        }
        lbl_8034765C->controls.state=-2;
    } else if(pad_record_table[0][2]&8) {
        lbl_80347658=sound_effect_play(1,1,0);
        if(lbl_8034765C->controls.selector>0) lbl_8034765C->controls.selector--;
        else lbl_8034765C->controls.selector=lbl_8034765C->controls.selector_max;
        if(lbl_8034765C->controls.enabled[lbl_8034765C->controls.selector]==0) {
            for(i=0;i<3;i++) {
                if(lbl_8034765C->controls.selector>0) lbl_8034765C->controls.selector--;
                else lbl_8034765C->controls.selector=lbl_8034765C->controls.selector_max;
                if(lbl_8034765C->controls.enabled[lbl_8034765C->controls.selector]==1)break;
            }
        }
        lbl_8034765C->controls.state=-2;
    } else if(pad_record_table[0][2]&4) {
        lbl_80347658=sound_effect_play(1,1,0);
        if(lbl_8034765C->controls.selector<lbl_8034765C->controls.selector_max) lbl_8034765C->controls.selector++;
        else lbl_8034765C->controls.selector=0;
        if(lbl_8034765C->controls.enabled[lbl_8034765C->controls.selector]==0) {
            for(i=0;i<3;i++) {
                if(lbl_8034765C->controls.selector<lbl_8034765C->controls.selector_max) lbl_8034765C->controls.selector++;
                else lbl_8034765C->controls.selector=0;
                if(lbl_8034765C->controls.enabled[lbl_8034765C->controls.selector]==1)break;
            }
        }
        lbl_8034765C->controls.state=-2;
    }
    if(lbl_8034765C->controls.enabled[lbl_8034765C->controls.selector]==0) lbl_8034765C->controls.selector=0;
    return lbl_8034765C->controls.state;
}
