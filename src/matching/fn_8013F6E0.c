typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef struct Command {s8 row,column,slot;s8 value,row_value;} Command;
extern s8 *ship_party_record(void);
extern s8 ship_command_window[];
extern void (*ship_command_type_callbacks[])(int);
extern void ship_status_gauge_set_target(int);
extern void ship_choice_grid_set_slot_and_row(Command *);
extern void ship_command_window_clear_empty_cells(void);
extern void ship_command_column_replay(int,int);
static inline int count_columns(void) {
 int count=0;s8 *table=ship_party_record();
 if(table)for(count=0;count<4;count++)if(table[count]<0)break;
 return count;
}
static inline int find_column(int column,int count) {
 int index=count;
 if(count>0 && count<=4)for(index=0;index<count;index++)if(ship_command_window[index*5+0x15]==column)break;
 return index;
}
static inline void reset_column(u8 *state) {
 Command command;int rows;int slot;int column;int row;rows=count_columns()*2;column=*(s8 *)(state+2);
  for(row=0;row<rows;row++)for(slot=0;slot<4;slot++) {
   command.row=row;command.column=column;command.slot=slot;
   command.value=command.row_value=-1;
   ship_choice_grid_set_slot_and_row(&command);
  }
 }
void ship_command_column_apply_and_replay(u8 *state) {
 int count=count_columns();
 int index=find_column(*(s8 *)(state+2),count);
 if(index<count) {
  int type=ship_command_window[index*5+0x14];
  if(type>=0 && type<8) {void (*callback)(int)=ship_command_type_callbacks[type];if(callback)callback(index);}
  if(state) {
   *(s16 *)(state+0x16)+=((s16 *)(state+0x18))[*(s8 *)(state+2)];
   ((s16 *)(state+0x18))[*(s8 *)(state+2)]=0;
   ship_status_gauge_set_target(*(s16 *)(state+0x16));
  }
 }
 reset_column(state);
 ship_command_window_clear_empty_cells();
 ship_command_column_replay(*(s8 *)(state+2),count);
}
