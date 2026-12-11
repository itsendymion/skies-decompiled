typedef unsigned char u8;

typedef struct {
    u8 first;
    u8 second;
    char pad[2];
    float value;
} ModeLabelNodeInitUnk;

/*
 * Initialises the 8-byte inner record of an mode_label_node_task node: two bytes
 * (the second is the node variant) and a float.
 */
void mode_label_node_init(ModeLabelNodeInitUnk *arg0, int arg1, int arg2, float arg3) {
    arg0->first = arg1;
    arg0->second = arg2;
    arg0->value = arg3;
}
