typedef signed char s8;
typedef signed short s16;
typedef struct Stats {
      s16 id, category, unknown;
      s16 values[8];
      s16 tail;
} Stats;
typedef struct Item {
      char pad0[0x18];
      s8 field18, field19;
      char pad1A[0xA];
} Item;
extern const Item ship_cannon_records[];
extern int item_category(int);
extern s16 inventory_item_value_by_kind(int,int);
int shop_fill_ship_part_stats(Stats *state,int id)
{
    int category;
    if((s16)id==-1)goto invalid;
    category=item_category(id);
    switch(category) {
    case 4:
    default:
    invalid:
    state->category=-1;
    state->id=id;
    state->values[7]=0;
    state->values[6]=0;
    state->values[5]=0;
    state->values[4]=0;
    state->values[3]=0;
    state->values[2]=0;
    state->values[1]=0;
    state->values[0]=0;
    return 0;
    case 5:
    case 6:
    state->category=category;
    state->id=id;
    state->values[0]=inventory_item_value_by_kind(id,0x10);
    state->values[3]=inventory_item_value_by_kind(id,0x13);
    state->values[1]=inventory_item_value_by_kind(id,2);
    state->values[2]=inventory_item_value_by_kind(id,3);
    state->values[4]=inventory_item_value_by_kind(id,6);
    state->values[5]=ship_cannon_records[(s16)id-0x190].field19;
    state->values[6]=ship_cannon_records[(s16)id-0x190].field18;
    state->values[7]=inventory_item_value_by_kind(id,4);
    state->tail=0;
    break;
    case 0:case 1:case 2:case 3:case 7:
    state->category=category;
    state->id=id;
    break;
    }
    return 1;
}
