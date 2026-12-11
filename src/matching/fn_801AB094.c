typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ShopMoveFiveWaySelectorRecord {
    char pad_00[0x28];
    void *value_28;
} ShopMoveFiveWaySelectorRecord;

typedef struct ShopMoveFiveWaySelectorPayload {
    char pad_00[0x0A];
    u8 index_0A;
    char pad_0B[0x225];
    ShopMoveFiveWaySelectorRecord *records[6];
} ShopMoveFiveWaySelectorPayload;

typedef struct ShopMoveFiveWaySelectorObject {
    char pad_00[0x24];
    ShopMoveFiveWaySelectorPayload *payload_24;
} ShopMoveFiveWaySelectorObject;

extern int menu_input_fires(int controller, int input);
extern void menu_sound_play(int index);
extern void panel_record_set_animation_state(void *record, u16 field_42, u16 field_48);

int shop_move_five_way_selector(ShopMoveFiveWaySelectorObject *self) {
    int changed = 0;
    u8 old_index = self->payload_24->index_0A;
    int i;
    int mode;

    if (menu_input_fires(0, 4) != 0) {
        changed = 1;
        if (self->payload_24->index_0A == 0) {
            self->payload_24->index_0A = 4;
        } else {
            self->payload_24->index_0A--;
        }

        if (self->payload_24->records[self->payload_24->index_0A] == 0) {
            for (i = 5; i; i--) {
                if (self->payload_24->records[self->payload_24->index_0A] != 0) {
                    break;
                }
                if (self->payload_24->index_0A == 0) {
                    self->payload_24->index_0A = 5;
                } else {
                    self->payload_24->index_0A--;
                }
            }
        }
    } else if (menu_input_fires(0, 5) != 0) {
        changed = 1;
        self->payload_24->index_0A++;
        if (self->payload_24->index_0A == 5) {
            self->payload_24->index_0A = 0;
        }

        if (self->payload_24->records[self->payload_24->index_0A] == 0) {
            for (i = 5; i; i--) {
                if (self->payload_24->records[self->payload_24->index_0A] != 0) {
                    break;
                }
                self->payload_24->index_0A++;
                if (self->payload_24->index_0A == 5) {
                    self->payload_24->index_0A = 0;
                }
            }
        }
    }

    if (old_index != self->payload_24->index_0A) {
        menu_sound_play(0);
    }

    mode = 0x14;
    if (self->payload_24->index_0A == 0) {
        mode = 0x15;
    }
    panel_record_set_animation_state(self->payload_24->records[0]->value_28, mode, 0);
    {
        ShopMoveFiveWaySelectorRecord *record = self->payload_24->records[1];
        void *value;
        if (record != 0) {
            mode = 0x14;
            value = record->value_28;
            if (self->payload_24->index_0A == 1) {
                mode = 0x15;
            }
            panel_record_set_animation_state(value, mode, 0);
        }
    }
    {
        ShopMoveFiveWaySelectorRecord *record = self->payload_24->records[2];
        void *value;
        if (record != 0) {
            mode = 0x14;
            value = record->value_28;
            if (self->payload_24->index_0A == 2) {
                mode = 0x15;
            }
            panel_record_set_animation_state(value, mode, 0);
        }
    }
    {
        ShopMoveFiveWaySelectorRecord *record = self->payload_24->records[3];
        void *value;
        if (record != 0) {
            mode = 0x14;
            value = record->value_28;
            if (self->payload_24->index_0A == 3) {
                mode = 0x15;
            }
            panel_record_set_animation_state(value, mode, 0);
        }
    }
    mode = 0x14;
    if (self->payload_24->index_0A == 4) {
        mode = 0x15;
    }
    panel_record_set_animation_state(self->payload_24->records[4]->value_28, mode, 0);

    return changed;
}
