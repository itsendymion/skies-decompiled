typedef signed int s32;

typedef void (*ChannelDetachCallback)(void);

typedef struct {
  void *slot[2];
} ChannelResources;

extern ChannelResources card_work_areas;

extern void *arena_allocate_tracked(s32 size);
extern void memory_card_slot1_detached(void);
extern void memory_card_slot0_detached(void);
extern void fn_80248DCC(s32 index, void *resource,
                        ChannelDetachCallback callback, s32 arg3);
extern void reset_button_track(void);
extern s32 fn_80245960(s32 index);
extern s32 fn_80249008(s32 index);
extern void arena_free_list0_clone(void *resource);

static inline void unmount_channel(s32 index) {
  if (card_work_areas.slot[index]) {
    s32 unmount_status;
    reset_button_track();
    unmount_status = fn_80249008(index);
    if (unmount_status == 0 || unmount_status == -3) {
      arena_free_list0_clone(card_work_areas.slot[index]);
      card_work_areas.slot[index] = 0;
    }
  }
}
static inline s32 wait_status(s32 index) {
  s32 status;
  do {
    reset_button_track();
    status = fn_80245960(index);
  } while (status == -1);
  return status;
}
extern s32 card_format_state;
typedef void (*CardCallback)(s32 channel, s32 result);
extern s32 fn_80249850(s32 index, CardCallback callback);
extern void memory_card_format_done_stub(s32 channel, s32 result);

s32 memory_card_format_step(s32 index, s32 *result) {
  s32 status;
  s32 callback_status;
  s32 success = 0;
  switch (card_format_state) {
  case 0:
    if (!card_work_areas.slot[index])
      card_work_areas.slot[index] = arena_allocate_tracked(0xA000);
    fn_80248DCC(index, card_work_areas.slot[index],
                index == 0 ? memory_card_slot0_detached : memory_card_slot1_detached, 0);
    status = wait_status(index);
    switch (status) {
    case 0:
    case -6:
    case -13:
      card_format_state = 1;
      break;
    default:
      *result = status;
      success = 1;
      break;
    }
    break;
  case 1:
    if ((callback_status = fn_80249850(index, memory_card_format_done_stub)) == 0 ||
        callback_status == -1) {
      card_format_state = 2;
    } else {
      unmount_channel(index);
      *result = callback_status;
      success = 1;
    }
    break;
  case 2:
    status = fn_80245960(index);
    if (status == -1)
      break;
    if (status == 0) {
      unmount_channel(index);
      *result = 0;
      success = 1;
    } else {
      unmount_channel(index);
      *result = status;
      success = 1;
    }
    break;
  default:
    *result = -128;
    success = 1;
    break;
  }
  return success;
}
