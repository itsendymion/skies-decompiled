typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandCharaFadeTaskState {
    s8 index_00;
    u8 pad_01[3];
    s8 alternate_index_04;
    u8 pad_05[0xE7];
    u32 status_EC;
    u32 flags_F0;
    u8 pad_F4[0x70];
    f32 intensity_164;
    u8 pad_168[0xA0];
    f32 alternate_intensity_208;
} BattleCommandCharaFadeTaskState;

typedef struct BattleCommandCharaFadeTaskInner {
    u8 pad_00[0x4C];
    BattleCommandCharaFadeTaskState *state_4C;
} BattleCommandCharaFadeTaskInner;

typedef struct BattleCommandCharaFadeTaskObject {
    u8 pad_00[0x24];
    BattleCommandCharaFadeTaskInner *inner_24;
} BattleCommandCharaFadeTaskObject;

typedef struct BattleCommandCharaFadeTaskResource {
    u8 pad_00[6];
    s16 flags_06;
    u8 pad_08[8];
    s16 fade_out_start_10;
    s16 fade_out_duration_12;
    s16 fade_in_start_14;
    s16 fade_in_duration_16;
    u16 selector_18;
    s16 width_1A;
    s16 height_1C;
    u16 flags_1E;
} BattleCommandCharaFadeTaskResource;

typedef struct BattleCommandCharaFadeTaskPayload {
    u16 timer_00;
    u8 pad_02[2];
    BattleCommandCharaFadeTaskObject *owner_04;
    f32 fade_in_step_08;
    f32 fade_out_step_0C;
    union {
        s8 storage_10[14];
        struct {
            s8 ids_10[13];
            u8 count_1D;
        } list;
    } selection;
    u8 pad_1E[2];
    BattleCommandCharaFadeTaskResource *resource_20;
} BattleCommandCharaFadeTaskPayload;

typedef struct BattleCommandCharaFadeTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandCharaFadeTaskPayload *payload_24;
} BattleCommandCharaFadeTaskTask;

typedef struct BattleCommandCharaFadeTaskGlobals {
    u8 pad_00[0x6C];
    u32 status_6C;
    u8 pad_70[0x154];
    s32 pending_1C4;
} BattleCommandCharaFadeTaskGlobals;

extern BattleCommandCharaFadeTaskObject *battle_character_tasks[14];
extern BattleCommandCharaFadeTaskGlobals battle_state;
extern const f32 lbl_80348704;
extern const f32 lbl_80348708;
extern const f32 lbl_80348738;

extern s32 battle_mld_add_reference(s32 count);
extern void battle_mld_file_id_release(s32 count);
extern s32 battle_object_is_ma_model(BattleCommandCharaFadeTaskObject *object);
extern s32 battle_characters_on_opposite_sides(s8 index, BattleCommandCharaFadeTaskObject *owner);
extern s32 battle_grid_scan_for_tile_with_fallback(BattleCommandCharaFadeTaskObject *owner, s8 state_offset, s8 mode,
                       s16 index, s16 width, s16 height);
extern BattleCommandCharaFadeTaskObject *battle_character_find_by_id_or_first(s8 index);
extern void battle_characters_unfade_not_listed(s8 *indices);
extern void battle_actors_clear_hidden_flag(s8 *indices, s8 mode, s32 count);
extern void battle_command_task_abort_check(BattleCommandCharaFadeTaskResource *resource, u8 *state);

void battle_command_chara_fade_task(BattleCommandCharaFadeTaskTask *task)
{
    BattleCommandCharaFadeTaskTask *self;
    BattleCommandCharaFadeTaskPayload *payload;
    BattleCommandCharaFadeTaskState *owner_state;
    f32 amount;
    s16 i;
    s16 selected_count;
	BattleCommandCharaFadeTaskState *state;
	s8 suppress_fade;

    self = task;
    payload = self->payload_24;
    amount = lbl_80348708;
    selected_count = 0;
    suppress_fade = 0;
    owner_state = payload->owner_04->inner_24->state_4C;

    if ((owner_state->status_EC & 0x00400000) != 0) {
        if (self->state_19 == 0) {
            battle_mld_add_reference(1);
        }
        self->state_19 = 0xFA;
    }

    if ((payload->resource_20->flags_1E & 0x8000) != 0) {
        if ((battle_state.status_6C & 0x08000000) != 0 &&
            payload->timer_00 >= payload->resource_20->fade_out_start_10 +
                                     payload->resource_20->fade_out_duration_12) {
            self->state_19 = 0xFA;
        }
        if ((battle_state.status_6C & 0x04000000) != 0) {
            self->state_19 = 0xFA;
        }
        if ((battle_state.status_6C & 0x02000000) != 0) {
            suppress_fade = 1;
        }
    }

    switch (self->state_19) {
    case 0:
        battle_mld_add_reference(1);
        for (i = 0; i < 14; i++) {
            payload->selection.storage_10[i] = -1;
        }

        for (i = 0; i < 14; i++) {
            if (battle_character_tasks[i] != 0 && battle_object_is_ma_model(battle_character_tasks[i]) == 0) {
                state = battle_character_tasks[i]->inner_24->state_4C;
                switch (payload->resource_20->selector_18) {
                case 14:
                    if (owner_state->alternate_index_04 != owner_state->index_00 &&
                        state->index_00 == owner_state->alternate_index_04) {
                        payload->selection.list.ids_10[selected_count++] = state->index_00;
                    }
                    break;
                case 0:
                case 6:
                    if (state->index_00 != owner_state->index_00 &&
                        battle_characters_on_opposite_sides(state->index_00, payload->owner_04) == 0) {
                        payload->selection.list.ids_10[selected_count++] = state->index_00;
                    }
                    break;
                case 1:
                case 7:
                    if (battle_characters_on_opposite_sides(state->index_00, payload->owner_04) != 0) {
                        payload->selection.list.ids_10[selected_count++] = state->index_00;
                    }
                    break;
                case 2:
                case 8:
                case 12:
                    if (state->index_00 != owner_state->index_00 &&
                        state->index_00 != owner_state->alternate_index_04 &&
                        battle_grid_scan_for_tile_with_fallback(payload->owner_04, 1, 2, state->index_00,
                                    payload->resource_20->width_1A,
                                    payload->resource_20->height_1C) == 0) {
                        payload->selection.list.ids_10[selected_count++] = state->index_00;
                    }
                    break;
                case 3:
                case 9:
                case 13:
                    if (state->index_00 != owner_state->index_00 &&
                        state->index_00 != owner_state->alternate_index_04 &&
                        battle_grid_scan_for_tile_with_fallback(payload->owner_04, 1, 1, state->index_00,
                                    payload->resource_20->width_1A,
                                    payload->resource_20->height_1C) == 0) {
                        payload->selection.list.ids_10[selected_count++] = state->index_00;
                    }
                    break;
                case 4:
                case 10:
                    if (battle_grid_scan_for_tile_with_fallback(payload->owner_04, 0, 0, state->index_00,
                                    payload->resource_20->width_1A,
                                    payload->resource_20->height_1C) != 0) {
                        payload->selection.list.ids_10[selected_count++] = state->index_00;
                    }
                    break;
				case 5:
				case 11:
					if (state->index_00 == owner_state->index_00) {
						payload->selection.list.ids_10[selected_count++] = owner_state->index_00;
					}
					break;
                default:
                    break;
                }
            }
        }
        payload->selection.list.count_1D = selected_count;
        self->state_19 = 1;
        /* fall through */

    case 1:
        if ((payload->resource_20->flags_1E & 0x20) != 0 &&
            payload->resource_20->fade_out_start_10 <= payload->resource_20->fade_in_start_14 &&
            payload->resource_20->fade_out_start_10 == payload->timer_00) {
            owner_state->intensity_164 = lbl_80348708;
        }

        if (payload->timer_00 >= payload->resource_20->fade_in_start_14 &&
            payload->resource_20->fade_in_duration_16 != 0) {
            payload->resource_20->fade_in_duration_16 = 1;
            if (payload->timer_00 == payload->resource_20->fade_in_start_14) {
                payload->fade_in_step_08 =
                    lbl_80348704 / payload->resource_20->fade_in_duration_16;
            }
            if (payload->timer_00 < payload->resource_20->fade_in_start_14 +
                                      payload->resource_20->fade_in_duration_16) {
                amount = payload->fade_in_step_08;
            }
        } else if (payload->timer_00 >= payload->resource_20->fade_out_start_10 &&
                   payload->resource_20->fade_out_duration_12 != 0 &&
                   suppress_fade == 0) {
            if (payload->timer_00 == payload->resource_20->fade_out_start_10) {
                payload->fade_out_step_0C =
                    lbl_80348738 / payload->resource_20->fade_out_duration_12;
                if ((payload->resource_20->flags_06 & 0x4000) != 0) {
                    battle_characters_unfade_not_listed(payload->selection.list.ids_10);
                }
            }
            if (payload->timer_00 < payload->resource_20->fade_out_start_10 +
                                      payload->resource_20->fade_out_duration_12) {
                amount = payload->fade_out_step_0C;
            }
        }

        if (payload->timer_00 >= payload->resource_20->fade_out_start_10 +
                                     payload->resource_20->fade_out_duration_12 &&
            payload->timer_00 >= payload->resource_20->fade_in_start_14 +
                                     payload->resource_20->fade_in_duration_16) {
            self->state_19 = 0xFA;
            battle_actors_clear_hidden_flag(payload->selection.list.ids_10, 1,
                        payload->selection.list.count_1D);
        }

        switch (payload->resource_20->selector_18) {
        case 12:
        case 13:
          if (owner_state->index_00 != owner_state->alternate_index_04) {
            BattleCommandCharaFadeTaskObject *object = battle_character_find_by_id_or_first(owner_state->alternate_index_04);
            object->inner_24->state_4C->intensity_164 = lbl_80348708;
          }
          break;
        }

        if (amount != lbl_80348708) {
            for (i = 0; i < 14; i++) {
                if (battle_character_tasks[i] != 0 &&
                    battle_object_is_ma_model(battle_character_tasks[i]) == 0) {
                    s16 j;
                    f32 *intensity;

                    state = battle_character_tasks[i]->inner_24->state_4C;
                    switch (payload->resource_20->selector_18) {
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                        intensity = &state->alternate_intensity_208;
                        break;
                    default:
                        intensity = &state->intensity_164;
                        break;
                    }
					if (*intensity > 0.0f) {
						*intensity = 0.0f;
                    }
                    for (j = 0; j < (s8)payload->selection.list.count_1D; j++) {
                        if (payload->selection.list.ids_10[j] == state->index_00) {
                            *intensity += amount;
                            state->flags_F0 |= 0x80000000;
                        }
                    }
                    if (*intensity <= lbl_80348738) {
                        *intensity = lbl_80348738;
                    } else if (*intensity > lbl_80348708) {
                        *intensity = lbl_80348708;
                    }
                }
            }
        }
        break;

    case 0xF9:
    case 0xFA:
        battle_mld_file_id_release(1);
        self->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;

    default:
        break;
    }

    payload->timer_00++;
    battle_command_task_abort_check(payload->resource_20, &self->state_19);
}
