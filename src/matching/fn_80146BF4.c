typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef struct CategoryStats { u8 pad00[0x28]; s16 modifiers[6]; } CategoryStats;
extern u8 *ship_battle_table;
extern const float lbl_8034A6B0,lbl_8034A6C0,lbl_8034A6D0;
extern const double lbl_8034A6B8,lbl_8034A6C8;
extern s32 game_rand(void);
s32 ship_card_damage_roll(s32 first,s32 second,s32 category,s32 index,s8 *selector) {
    s32 base=first*2-second;
    s32 special=0;
    s32 factor;
    CategoryStats *record;
    u8 *entry;
    float amount;
    s32 value;
    if (base<0) base=0;
    if (selector[1]==0) {
        record=*(CategoryStats **)(ship_battle_table+0x24);
        entry=ship_battle_table+index*0x3E;
        factor=*(s16 *)(entry+0x38);
        if ((s32)entry[0x52]==3) special=1;
    } else {
        record=*(CategoryStats **)(ship_battle_table+0x20);
        entry=ship_battle_table+index*0x3E;
        factor=*(s16 *)(entry+0x36);
        if ((s32)entry[0x3A]==3) special=1;
    }
    amount=(float)base;
    amount*=(float)factor;
    amount/=lbl_8034A6B0;
    value=(s32)(lbl_8034A6B8*(amount*(lbl_8034A6C0*game_rand())));
    amount*=lbl_8034A6C8;
    value+=amount;
    if ((game_rand() & 7)==0) value++;
    if (category<0) category=0;
    amount=(float)value;
    if (category<6) {
        amount*=record->modifiers[category];
        amount/=lbl_8034A6B0;
    }
    if (special) amount*=lbl_8034A6D0;
    return (s32)amount;
}
