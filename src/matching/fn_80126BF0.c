typedef unsigned char u8;

extern void *memset(void *destination, int value, unsigned long size);

extern u8 ship_selector_descriptor_init_type2(void *object);
extern u8 ship_selector_descriptor_init_mode4_a(void *object);
extern u8 ship_selector_init_last(void *object);
extern u8 ship_selector_descriptor_init_mode3_b(void *object);
extern u8 ship_selector_config_init_two_rows(void *object);
extern u8 ship_selector_config_init_five_rows(void *object);
extern u8 ship_selector_descriptor_init_mode4_b(void *object);
extern u8 ship_selector_init_first(void *object);
extern u8 ship_selector_descriptor_init_mode2_b(void *object);
extern u8 ship_selector_descriptor_init_mode_b(void *object);
extern u8 ship_selector_descriptor_init_type3(void *object);
extern u8 ship_selector_descriptor_init_type20_b(void *object);
extern u8 ship_selector_descriptor_init_type20_a(void *object);
extern u8 ship_selector_descriptor_init_mode3_a(void *object);
extern u8 ship_selector_descriptor_init_mode2_a(void *object);
extern u8 ship_animation_config_init(void *object);

extern const float lbl_8034A234;

void ship_selector_resource_record_init(void *context, void *object)
{
    u8 *context_bytes = context;
    u8 *object_bytes = object;

    memset(object_bytes + 0x6C, 0xFF, 0xC8);

    switch ((signed char)object_bytes[4]) {
    case 0x18:
        object_bytes[0x18] = ship_selector_descriptor_init_type2(object_bytes + 0x6C);
        *(float *)(context_bytes + 0x190) *= lbl_8034A234;
        *(int *)(object_bytes + 0x24) = 0x8000;
        break;
    case 0x19:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_mode4_a((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x8000;
        break;
    case 0x23:
        ((u8 *)object)[0x18] = ship_selector_init_last((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x6A;
        break;
    case 0x1A:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_mode3_b((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x68;
        ((u8 *)object)[0x17] = 1;
        break;
    case 0x1B:
        ((u8 *)object)[0x18] = ship_selector_config_init_two_rows((u8 *)object + 0x6C);
        *(float *)((u8 *)context + 0x190) *= lbl_8034A234;
        *(int *)((u8 *)object + 0x24) = 0x60;
        break;
    case 0x24:
        ((u8 *)object)[0x18] = ship_selector_config_init_five_rows((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x6E2;
        break;
    case 0x25:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_mode4_b((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x62;
        break;
    case 0x26:
        ((u8 *)object)[0x18] = ship_selector_init_first((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x20;
        break;
    case 0x28:
    case 0x29:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_mode2_b((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x62;
        break;
    case 0x1D:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_mode_b((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x10062;
        break;
    case 0x1E:
    case 0x1F:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_type3((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x62;
        break;
    case 0x20:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_type20_b((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x1062;
        break;
    case 0x33:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_type20_a((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x3060;
        break;
    case 0x1C:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_mode3_a((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x14840;
        break;
    case 0x32:
        ((u8 *)object)[0x18] = ship_selector_descriptor_init_mode2_a((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x2040;
        break;
    default:
        ((u8 *)object)[4] = 0;
        ((u8 *)object)[0x18] = ship_animation_config_init((u8 *)object + 0x6C);
        *(int *)((u8 *)object + 0x24) = 0x40;
        break;
    }
}
