typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u8 pad[0x198];
    u32 field_198;
} WordPredicateRecord;

/* Route gate callback slot 5 "ready" (housein2_gate_name, route_gate_task):
 * returns 1 when the completion word +0x198 is set. */
u32 route_gate_ready_callback(WordPredicateRecord *arg0) {
    u32 value = arg0->field_198;
    return (-value | value) >> 31;
}
