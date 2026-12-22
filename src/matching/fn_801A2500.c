typedef signed int s32;

typedef void (*Fn801A2500Callback)(void);

typedef struct {
  void *slot[2];
} MemoryCardMountAndCheckResourceTable;

extern MemoryCardMountAndCheckResourceTable card_work_areas;
extern s32 card_mounted[2];

extern void *arena_allocate_tracked(s32 size);
extern void memory_card_slot1_detached(void);
extern void memory_card_slot0_detached(void);
extern void fn_80248DCC(s32 index, void *resource, Fn801A2500Callback callback,
                        s32 arg3);
extern void reset_button_track(void);
extern s32 fn_80245960(s32 index);
extern void fn_802480AC(s32 index, s32 *result, s32 arg2);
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
s32 memory_card_mount_and_check(s32 index, s32 *out) {
  s32 stack_result, status, result;
  if (!card_work_areas.slot[index])
    card_work_areas.slot[index] = arena_allocate_tracked(0xA000);
  fn_80248DCC(index, card_work_areas.slot[index],
              index == 0 ? memory_card_slot0_detached : memory_card_slot1_detached, 0);
  status = wait_status(index);
  switch (status) {
  case 0:
  case -6:
    fn_802480AC(index, &stack_result, 0);
    if ((status = wait_status(index)) != 0) {
      unmount_channel(index);
      result = 0;
    } else {
      card_mounted[index] = 1;
      result = 1;
    }
    break;
  default:
    unmount_channel(index);
    result = 0;
    break;
  }
  if (out)
    *out = status;
  return result;
}
