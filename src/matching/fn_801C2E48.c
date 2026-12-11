typedef signed short s16;
typedef signed int s32;

typedef struct ShopFillEquipmentStatsState {
    s16 id;
    s16 category;
    s16 value_4;
    s16 values[7];
} ShopFillEquipmentStatsState;

extern s32 item_category(s32 value);
extern s16 inventory_item_value_by_kind(s32 arg0, s32 arg1);

int shop_fill_equipment_stats(ShopFillEquipmentStatsState *state, s32 id) {
    s32 category;

    if ((s16)id == -1) {
        goto invalid;
    }

    category = item_category(id);
    switch (category) {
    case 4:
    default:
    invalid:
        state->category = -1;
        state->id = id;
        state->value_4 = -1;
        state->values[6] = 0;
        state->values[5] = 0;
        state->values[4] = 0;
        state->values[3] = 0;
        state->values[2] = 0;
        state->values[1] = 0;
        state->values[0] = 0;
        return 0;
    case 0:
    case 1:
    case 2:
        state->category = category;
        state->id = id;
        state->value_4 = -1;
        state->values[0] = inventory_item_value_by_kind(id, 0x10);
        state->values[1] = inventory_item_value_by_kind(id, 0x11);
        state->values[2] = inventory_item_value_by_kind(id, 0x01);
        state->values[3] = inventory_item_value_by_kind(id, 0x12);
        state->values[4] = inventory_item_value_by_kind(id, 0x13);
        state->values[5] = inventory_item_value_by_kind(id, 0x14);
        state->values[6] = inventory_item_value_by_kind(id, 0x04);
        break;
    case 3:
        state->category = category;
        state->id = id;
        break;
    case 5:
    case 6:
        state->category = category;
        state->id = id;
        break;
    case 7:
        state->category = category;
        state->id = id;
        break;
    }

    return 1;
}
