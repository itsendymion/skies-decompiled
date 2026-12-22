typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
  int unknown0, blocks, free_slots, count, channel;
  u8 slot, limit;
  u16 completed, total;
  u8 flag1a, flag1b, pad1c[8];
} State;
typedef struct {
  int status;
  u16 first, second;
  u32 time;
  short level;
  u8 party[4], name[8], pad1a[18];
} Slot;
typedef struct {
  u8 pad0[20];
  int count;
  u8 pad18[4];
  float progress;
  Slot slots[7];
  u8 pad154[0xFC];
  int complete;
  u8 pad254[8];
  int result[2];
} OwnerState;
typedef struct {
  u8 pad0[36];
  OwnerState *state;
} Owner;
typedef struct {
  u8 pad0[8];
  Owner *owner;
  u8 padc[12];
  u8 flags, phase;
  u8 pad1a[10];
  State *state;
  u8 *buffer;
} Task;
typedef struct {
  u8 prefix[0x1B];
  s8 level;
  u8 pad1c[0x31C];
  u8 party[4];
  u8 pad33c[0x2EAC];
  u16 second, first;
  u32 time;
  u16 unknown31f0;
  u8 name[8];
  u16 unknown31fa;
  u32 checksum;
} SaveHeader;
typedef struct {
  u32 words[5];
} CardInfo;
extern int card_mounted[2], card_write_in_progress;
extern void *card_work_areas[2];
extern char save_file_name[], save_file_name_base[], save_image_signature[], memory_card_has_skies_save_format[6];
extern int memory_card_mount_and_check(int, int *), memory_card_map_status(int),
    fn_80245990(int, int *, int *), memory_card_find_skies_save(int, char *, int *);
extern int fn_80249B18(int, char *, CardInfo *),
    fn_8024A46C(CardInfo *, void *, int, int), fn_80249C90(CardInfo *),
    fn_80249008(int), fn_8025EF88(const void *, const void *);
extern void fn_8025CB24(char *, const char *, ...),
    fn_8025F120(char *, const char *), fn_8025F0B0(char *, const char *),
    arena_free_list0_clone(void *), reset_button_track(void);
extern void *arena_allocate_tracked(int), *memcpy(void *, const void *, u32);
static inline u32 checksum(const void *buffer, u32 bytes) {
  const u32 *data;
  u32 sum, i;
  if (!buffer)
    return 0;
  data = buffer;
  bytes >>= 2;
  sum = 0;
  for (i = 0; i < bytes; i++)
    sum ^= *data++;
  return sum;
}
static inline void unmount_channel(int channel) {
  if (card_work_areas[channel]) {
    int status;
    reset_button_track();
    status = fn_80249008(channel);
    if (status == 0 || status == -3) {
      arena_free_list0_clone(card_work_areas[channel]);
      card_work_areas[channel] = 0;
    }
  }
}
void memory_card_scan_slot(Task *task) {
  SaveHeader *data;

  Owner *owner = task->owner;
  OwnerState *owner_state = owner->state;
  int *result = &owner_state->result[task->state->channel];
  int error, exists, files, bytes;
  char suffix[8];
  CardInfo info;
  if (task->phase > 254 && card_mounted[task->state->channel] == 0) {
    *result = 1;
    task->phase = 4;
  }
  switch (task->phase) {
  case 0:
  case 254: {
    int free_slots, query_result, channel;
    card_write_in_progress = 1;
    task->state->slot = 0;
    if (memory_card_mount_and_check(task->state->channel, &error) == 0) {
      *result = memory_card_map_status(error);
      task->state->free_slots = 0;
      task->phase = 4;
      break;
    }
    task->state->count = 0;
    owner->state->count = 0;
    channel = task->state->channel;
    do {
      query_result = fn_80245990(channel, &bytes, &files);
    } while (query_result == -1);
    if (query_result == 0) {
      if (files <= 0)
        free_slots = 0;
      else {
        free_slots = bytes / 24576;
        if (free_slots > 7)
          free_slots = 7;
      }
    } else
      free_slots = 0;
    task->state->free_slots = free_slots;
    *result = 0;
    task->phase = 1;
    break;
  }
  case 1:
    fn_8025CB24(suffix, memory_card_has_skies_save_format, task->state->slot);
    fn_8025F120(save_file_name, save_file_name_base);
    fn_8025F0B0(save_file_name, suffix);
    error = memory_card_find_skies_save(task->state->channel, save_file_name, &exists);
    if (error == 0) {
      if (exists) {
        owner->state->slots[task->state->slot].status = 2;
        task->state->count++;
        goto next_slot;
      } else {
        task->state->count++;
        task->phase = 2;
        break;
      }
    } else if (error == -4) {
      if (task->state->free_slots > 0) {
        owner->state->slots[task->state->slot].status = 0;
        task->state->count++;
        task->state->free_slots--;
      } else
        owner->state->slots[task->state->slot].status = 3;
    next_slot:
      task->state->slot++;
      task->state->completed++;
      if (task->state->slot >= task->state->limit) {
        task->state->flag1a = 0;
        task->state->flag1b = 0;
        task->phase = 4;
      }
      break;
    } else {
      *result = memory_card_map_status(error);
      task->phase = 4;
      break;
    }

  case 2:
    task->state->blocks = 3;
    owner->state->slots[task->state->slot].status = 1;
    task->buffer = arena_allocate_tracked(24576);
    do {
      error = fn_80249B18(task->state->channel, save_file_name, &info);
    } while (error == -1);
    if (error == 0) {
      do {
        error = fn_8024A46C(&info, task->buffer, task->state->blocks << 13, 0);
      } while (error == -1);
      fn_80249C90(&info);
    }
    if (error != 0) {
      task->state->count = 0;
      owner->state->count = 0;
      task->phase = 4;
      *result = 1;
    } else
      task->phase = 3;
    break;
  case 3: {
    data = (SaveHeader *)(task->buffer + 0x1440);
    if (data->checksum != checksum((u32 *)data, 0x31FC)) {
      owner->state->slots[task->state->slot].status = 2;
    } else if (fn_8025EF88(data, save_image_signature) != 0) {
      owner->state->slots[task->state->slot].status = 4;
    } else {
      owner->state->slots[task->state->slot].status = 1;
      owner->state->slots[task->state->slot].first = data->first;
      owner->state->slots[task->state->slot].second = data->second;
      owner->state->slots[task->state->slot].time = data->time;
      owner->state->slots[task->state->slot].level = data->level;
      owner->state->slots[task->state->slot].party[0] = data->party[0];
      owner->state->slots[task->state->slot].party[1] = data->party[1];
      owner->state->slots[task->state->slot].party[2] = data->party[2];
      owner->state->slots[task->state->slot].party[3] = data->party[3];
      memcpy(owner->state->slots[task->state->slot].name, data->name, 8);
    }
    arena_free_list0_clone(task->buffer);
    task->buffer = 0;
    task->phase = 1;
    goto next_slot;
  }
  case 4: {
    unmount_channel(task->state->channel);
    owner->state->count = task->state->count;
    owner->state->complete = 1;
    card_write_in_progress = 0;
  }
  case 255:
    if (task->buffer) {
      arena_free_list0_clone(task->buffer);
      task->buffer = 0;
    }
    task->flags |= 0x40;
    return;
  }
  owner->state->progress =
      (float)task->state->completed / (float)task->state->total;
}
