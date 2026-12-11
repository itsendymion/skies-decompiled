typedef struct ShopResetPartySelectChildrenState {
    unsigned char value_00;
    char pad_01[0x7];
    int value_08;
} ShopResetPartySelectChildrenState;

typedef struct ShopResetPartySelectChildrenData {
    char pad_00[0x1E];
    unsigned char value_1E;
} ShopResetPartySelectChildrenData;

typedef struct ShopResetPartySelectChildrenComponent {
    char pad_00[0x24];
    ShopResetPartySelectChildrenState *state_24;
    void *record_28;
    char pad_2C[0x4];
    ShopResetPartySelectChildrenData *data_30;
} ShopResetPartySelectChildrenComponent;

typedef struct ShopResetPartySelectChildrenContext {
    char pad_00[0x1F8];
    ShopResetPartySelectChildrenComponent *component_1F8;
    ShopResetPartySelectChildrenComponent *component_1FC;
    ShopResetPartySelectChildrenComponent *component_200;
    ShopResetPartySelectChildrenComponent *component_204;
    char pad_208[0xC];
    ShopResetPartySelectChildrenComponent *component_214;
    ShopResetPartySelectChildrenComponent *component_218;
    ShopResetPartySelectChildrenComponent *component_21C;
} ShopResetPartySelectChildrenContext;

typedef struct ShopResetPartySelectChildrenObject {
    char pad_00[0x24];
    ShopResetPartySelectChildrenContext *context_24;
} ShopResetPartySelectChildrenObject;

extern const float lbl_8034B7C8;
extern const float lbl_8034B7CC;
extern const float lbl_8034B7D0;
extern const float lbl_8034B7D8;
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);
extern void panel_record_start_two_axis(void *record, int duration, int field_48,
                        float first, float second);
extern void panel_record_start_transition(void *record, int duration, int field_48,
                        float value);

void shop_reset_party_select_children(ShopResetPartySelectChildrenObject *self) {
    self->context_24->component_1F8->state_24->value_00 = 0;
    self->context_24->component_204->state_24->value_00 = 0;
    self->context_24->component_1FC->state_24->value_00 = 0;
    self->context_24->component_218->state_24->value_00 = 0;
    self->context_24->component_214->state_24->value_00 = 0;

    self->context_24->component_1F8->state_24->value_00 = 0;
    panel_record_start_transition(self->context_24->component_1F8->record_28, 6, 4,
                lbl_8034B7D8);
    panel_record_set_animation_state(self->context_24->component_1F8->record_28, 0xF, 0);

    self->context_24->component_204->state_24->value_00 = 0;
    panel_record_start_transition(self->context_24->component_204->record_28, 6, 4,
                lbl_8034B7D8);
    panel_record_set_animation_state(self->context_24->component_204->record_28, 0xF, 1);

    self->context_24->component_1FC->state_24->value_00 = 0;
    panel_record_start_transition(self->context_24->component_1FC->record_28, 6, 4,
                lbl_8034B7D8);
    panel_record_set_animation_state(self->context_24->component_1FC->record_28, 0xF, 2);

    self->context_24->component_218->state_24->value_00 = 0;
    panel_record_start_transition(self->context_24->component_218->record_28, 6, -1,
                lbl_8034B7D0);
    panel_record_set_animation_state(self->context_24->component_218->record_28, 0xF, 0);

    self->context_24->component_214->state_24->value_00 = 0;
    panel_record_start_two_axis(self->context_24->component_214->record_28, 6, -1,
                lbl_8034B7C8, lbl_8034B7CC);
    panel_record_set_animation_state(self->context_24->component_214->record_28, 0xF, 1);

    self->context_24->component_21C->state_24->value_00 = 0;
    panel_record_start_transition(self->context_24->component_21C->record_28, 6, -1,
                lbl_8034B7D8);
    panel_record_set_animation_state(self->context_24->component_21C->record_28, 0xF, 1);
    self->context_24->component_21C->state_24->value_08 = 0xFFFF;
    self->context_24->component_218->data_30->value_1E = 0;
}
