typedef signed char s8;
typedef unsigned char u8;

typedef struct {
    int value;
    u8 flag;
} StatusEquipmentNodeInitUnk;

/*
 * Initialises an status_equipment_panel_run node record: sign-extended byte at +0 and
 * a byte at +4.
 */
void status_equipment_node_init(StatusEquipmentNodeInitUnk *arg0, int arg1, int arg2) {
    arg0->value = (s8)arg1;
    arg0->flag = arg2;
}
