typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn800C682CObject {
    u8 reserved_00[0x19];
    u8 status_19;
} Fn800C682CObject;

typedef struct Fn800C682CController {
    u32 value_00;
    u32 value_04;
    u32 flags_08;
} Fn800C682CController;

extern u32 map_object_draw_toggle;
extern Fn800C682CController *pad_record_table[];

void toggle_button_task(Fn800C682CObject *object) {
    switch (object->status_19) {
    case 0:
        map_object_draw_toggle = 0;
        object->status_19 = 1;
    case 1:
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            map_object_draw_toggle = ~map_object_draw_toggle;
        }
        break;
    case 2:
    case 0xFE:
        break;
    }
}
