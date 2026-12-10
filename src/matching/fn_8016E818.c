extern void label_node_setup_style0(void *object);
extern void label_node_setup_style1(void *object);
extern void label_node_setup_style2(void *object);
extern void label_node_setup_style3(void *object);

void label_node_setup_style(void *object, int mode) {
    switch (mode) {
    case 0:
        label_node_setup_style0(object);
        break;
    case 1:
        label_node_setup_style1(object);
        break;
    case 2:
        label_node_setup_style2(object);
        break;
    case 3:
        label_node_setup_style3(object);
        break;
    }
}
