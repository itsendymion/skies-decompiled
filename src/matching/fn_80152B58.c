typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;
typedef double f64;

typedef struct ShipEffectSlotBindRoot {
    u8 pad_000[0x10];
    void *data_10;
} ShipEffectSlotBindRoot;

typedef struct ShipEffectSlotBindAnimation {
    u8 pad_000[0x44];
    f32 x_044;
    f32 y_048;
    f32 z_04C;
} ShipEffectSlotBindAnimation;

typedef struct ShipEffectSlotBindModel {
    u8 pad_000[0x1C8];
    ShipEffectSlotBindAnimation *animation_1C8;
    u8 pad_1CC[0x18];
    s32 value_1E4;
    u8 pad_1E8[0x0A];
    s8 enabled_1F2;
} ShipEffectSlotBindModel;

typedef struct ShipEffectSlotBindObject {
    u8 pad_000[0x24];
    ShipEffectSlotBindModel *model_024;
} ShipEffectSlotBindObject;

typedef struct ShipEffectSlotBindSelf {
    s32 value_000;
    s32 value_004;
    s32 mode_008;
    f32 x_00C;
    f32 y_010;
    f32 z_014;
    u8 pad_018[0x0C];
    u32 resource_024;
    ShipEffectSlotBindObject *object_028;
    s32 active_02C;
    s32 resource_a_030;
    s32 handle_a_034;
    s32 resource_b_038;
    s32 handle_b_03C;
    s32 timer_040;
    void *handle_b_044;
    s32 resource_c_048;
    s32 resource_d_04C;
    s32 handle_c_050;
    s32 resource_e_054;
    s32 handle_d_058;
    void *handle_a_05C;
    void *handle_c_060;
    void *handle_d_064;
    s32 value_068;
    void *state_06C;
} ShipEffectSlotBindSelf;

extern ShipEffectSlotBindRoot *route_owners[2];
extern const f32 lbl_8034A8A8;
extern const f32 lbl_8034A8B8;
extern const f64 lbl_8034A8C0;

extern void *field_index_spawned_object(u32 resource);
extern void ship_resource_hook_loaded_empty(s32 resource);
extern void ship_resource_hook_missing_empty(s32 resource);
extern s32 sync_sequence_destroy(u16 handle);
extern void *effect_manager_copy(u16 resource, u16 handle);
extern void ship_display_control_configure_emitter(void *state, void *data, s32 mode,
                        s32 resource_c, s32 resource_e, s32 value,
                        ShipEffectSlotBindObject *object);

void ship_effect_slot_bind(ShipEffectSlotBindSelf *self, s32 value, s32 value_2,
                  s32 value_3, s32 mode, s32 resource_object,
                  s32 resource_b, s32 resource_a, s32 resource_c,
                  s32 resource_d, s32 resource_e, s32 unused)
{
    self->value_000 = value_2;
    self->value_068 = value_3;
    self->value_004 = value;
    self->mode_008 = mode;
    self->resource_c_048 = resource_e;

    if (resource_b != 0) {
        if (field_index_spawned_object(resource_b) == 0) {
            ship_resource_hook_missing_empty(resource_b);
            self->handle_b_044 = 0;
            resource_b = 0x2774;
        }
        if (self->resource_b_038 != resource_b) {
            if (self->resource_b_038 != 0) {
                sync_sequence_destroy(self->handle_b_03C);
            }
            self->resource_b_038 = resource_b;
            self->handle_b_044 = effect_manager_copy(resource_b, self->handle_b_03C);
        }
    }

    self->handle_a_05C = 0;
    if (resource_a != 0) {
        if (field_index_spawned_object(resource_a) == 0) {
            ship_resource_hook_missing_empty(resource_a);
            self->handle_a_05C = 0;
        } else if (self->resource_a_030 != resource_a) {
            if (self->resource_a_030 != 0) {
                sync_sequence_destroy(self->handle_a_034);
            }
            self->resource_a_030 = resource_a;
            self->handle_a_05C = effect_manager_copy(resource_a, self->handle_a_034);
        }
    }

    self->handle_c_060 = 0;
    if (resource_c != 0) {
        if (field_index_spawned_object(resource_c) == 0) {
            ship_resource_hook_missing_empty(resource_c);
            self->handle_c_060 = 0;
        } else if (self->resource_d_04C != resource_c) {
            if (self->resource_d_04C != 0) {
                sync_sequence_destroy(self->handle_c_050);
            }
            self->resource_d_04C = resource_c;
            self->handle_c_060 = effect_manager_copy(resource_c, self->handle_c_050);
        }
    }

    self->handle_d_064 = 0;
    if (resource_d != 0) {
        if (field_index_spawned_object(resource_d) == 0) {
            ship_resource_hook_missing_empty(resource_d);
            self->handle_d_064 = 0;
        } else if (self->resource_e_054 != resource_d) {
            if (self->resource_e_054 != 0) {
                sync_sequence_destroy(self->handle_d_058);
            }
            self->resource_e_054 = resource_d;
            self->handle_d_064 = effect_manager_copy(resource_d, self->handle_d_058);
        }
    }

    if (resource_object != 0) {
        void *resource_handle = field_index_spawned_object(resource_object);

        if (resource_handle == 0) {
            ship_resource_hook_missing_empty(resource_object);
            self->object_028 = 0;
            self->x_00C = lbl_8034A8A8;
            self->y_010 = lbl_8034A8A8;
            self->z_014 = lbl_8034A8B8;
        } else {
            self->resource_024 = resource_object;
            self->object_028 = (ShipEffectSlotBindObject *)resource_handle;
            self->object_028->model_024->value_1E4 = value_3;
            if (self->object_028->model_024->enabled_1F2 != 0) {
                ship_resource_hook_loaded_empty(resource_object);
            }
            self->object_028->model_024->enabled_1F2 = 1;
        }
    }

    if (mode < 2) {
        if (self->handle_a_05C != 0 && self->handle_c_060 != 0 &&
            self->object_028 != 0) {
            self->active_02C = 1;
        }
    } else if (mode == 3) {
        if (self->handle_c_060 != 0 && self->object_028 != 0) {
            self->active_02C = 1;
        }
    }

    if (self->state_06C != 0 && self->active_02C != 0) {
        ship_display_control_configure_emitter(self->state_06C,
                    (u8 *)route_owners[value_2]->data_10 + 0x18,
                    mode, resource_c, resource_d, value_3,
                    self->object_028);
    }

    if (self->object_028 != 0) {
        self->x_00C = self->object_028->model_024->animation_1C8->x_044;
        self->y_010 = self->object_028->model_024->animation_1C8->y_048;
        self->z_014 = (f32)(lbl_8034A8C0 +
                             self->object_028->model_024->animation_1C8->z_04C);
    } else {
        self->x_00C = lbl_8034A8A8;
        self->y_010 = lbl_8034A8A8;
        self->z_014 = lbl_8034A8B8;
    }
}
