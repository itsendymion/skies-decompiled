typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShopStepItemCategoryGlobal {
    u8 pad_00[0x30];
    u32 *values;
} ShopStepItemCategoryGlobal;

extern ShopStepItemCategoryGlobal *shop_screen_task;

void shop_step_item_category(u8 *object, u32 arg)
{
    u8 *owner = *(u8 **)(object + 0x24);
    u8 *state = *(u8 **)(owner + 0x218);
    u8 *descriptor = *(u8 **)(state + 0x30);
    u16 mode = *(u16 *)(descriptor + 0x1C);
    int direction = (u8)arg;
    u16 value;
    int i;

    switch (direction) {
    case 0:
        *(u16 *)(descriptor + 0x1C) = 0;
        goto forward;
    case 2:
        if (*(u16 *)(descriptor + 0x1C) == 4) {
            *(u16 *)(descriptor + 0x1C) = 0;
        } else {
            *(u16 *)(descriptor + 0x1C) += 1;
        }
    case 1:
forward:
        for (i = 0; i < 5; i++) {
            descriptor = *(u8 **)(*(u8 **)(*(u8 **)(object + 0x24) + 0x218) + 0x30);
            switch (*(u16 *)(descriptor + 0x1C)) {
            case 0: value = shop_screen_task->values[0xF3]; break;
            case 1: value = shop_screen_task->values[0]; break;
            case 2: value = shop_screen_task->values[0x51]; break;
            case 3: value = shop_screen_task->values[0xA2]; break;
            case 4: value = shop_screen_task->values[0x144]; break;
            default: value = 0; break;
            }
            if (value == 0) {
                descriptor = *(u8 **)(state + 0x30);
                *(u16 *)(descriptor + 0x1C) += 1;
                descriptor = *(u8 **)(state + 0x30);
                if (*(u16 *)(descriptor + 0x1C) == 5) {
                    *(u16 *)(descriptor + 0x1C) = 0;
                }
            } else {
                break;
            }
        }
        descriptor = *(u8 **)(state + 0x30);
        if ((int)mode != (int)*(u16 *)(descriptor + 0x1C)) {
            *(u16 *)(descriptor + 0x18) = 0;
            descriptor = *(u8 **)(state + 0x30);
            *(u16 *)(descriptor + 0x1A) = 0;
            *(u16 *)(*(u8 **)(state + 0x38) + 0x0C) = 0;
        }
forward_return:
        return;
    case 3:
        goto backward_setup;
    default:
        goto forward_return;
    }

backward_setup:
    if (mode == 0) {
        descriptor = *(u8 **)(state + 0x30);
        *(u16 *)(descriptor + 0x1C) = 5;
    }
    descriptor = *(u8 **)(state + 0x30);
    *(u16 *)(descriptor + 0x1C) -= 1;
    for (i = 0; i < 5; i++) {
        descriptor = *(u8 **)(*(u8 **)(*(u8 **)(object + 0x24) + 0x218) + 0x30);
        switch (*(u16 *)(descriptor + 0x1C)) {
        case 0: value = shop_screen_task->values[0xF3]; break;
        case 1: value = shop_screen_task->values[0]; break;
        case 2: value = shop_screen_task->values[0x51]; break;
        case 3: value = shop_screen_task->values[0xA2]; break;
        case 4: value = shop_screen_task->values[0x144]; break;
        default: value = 0; break;
        }
        if (value == 0) {
            descriptor = *(u8 **)(state + 0x30);
            if (*(u16 *)(descriptor + 0x1C) == 0) {
                *(u16 *)(descriptor + 0x1C) = 5;
            }
            descriptor = *(u8 **)(state + 0x30);
            *(u16 *)(descriptor + 0x1C) -= 1;
        } else {
            break;
        }
    }

    descriptor = *(u8 **)(state + 0x30);
    if ((int)mode != (int)*(u16 *)(descriptor + 0x1C)) {
        *(u16 *)(descriptor + 0x18) = 0;
        descriptor = *(u8 **)(state + 0x30);
        *(u16 *)(descriptor + 0x1A) = 0;
        *(u16 *)(*(u8 **)(state + 0x38) + 0x0C) = 0;
    }
}
