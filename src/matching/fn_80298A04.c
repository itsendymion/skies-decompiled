typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct RenderTextureBindRecordToEntrySlot {
    void *owner;
    u32 field_04[0x10];
    u32 references;
} RenderTextureBindRecordToEntrySlot;

typedef struct RenderTextureBindRecordToEntryRecord {
    u32 size_code;
    u32 control;
    s32 mode;
    RenderTextureBindRecordToEntrySlot *slot;
    s32 references;
    u32 field_14;
} RenderTextureBindRecordToEntryRecord;

typedef struct RenderTextureBindRecordToEntryBinding {
    void *resource;
    s32 flags;
    RenderTextureBindRecordToEntryRecord *record;
} RenderTextureBindRecordToEntryBinding;

typedef struct RenderTextureBindRecordToEntryObject {
    RenderTextureBindRecordToEntryBinding *bindings;
} RenderTextureBindRecordToEntryObject;

typedef struct RenderTextureBindRecordToEntryTexture {
    u32 format;
    u16 width;
    u16 height;
} RenderTextureBindRecordToEntryTexture;

extern RenderTextureBindRecordToEntryRecord *texture_record_table;
extern s32 render_texture_live_count;

/* Declared without prototypes in this unit: retail passes the 32-bit format
 * word unnarrowed to both callees, whose definitions take an unsigned char. */
extern s32 render_texture_acquire_record();
extern s32 render_texture_format_is_palettised();
extern s32 render_texture_take_free_record(RenderTextureBindRecordToEntryRecord **out_record, RenderTextureBindRecordToEntrySlot **out_slot);
extern s32 render_texture_build_new_record(RenderTextureBindRecordToEntryRecord *record, RenderTextureBindRecordToEntryTexture *texture);
extern void render_texture_pack_hardware_words(RenderTextureBindRecordToEntryRecord *record);

/* Same body as render_texture_bind_record_to_entry_wrapper (same unit); retail inlines it at both call sites. */
static inline void bind_record(RenderTextureBindRecordToEntryObject *object, int binding_index, int record_index)
{
    object->bindings[binding_index].record = &texture_record_table[record_index];
    object->bindings[binding_index].flags |= 0x200000;
}

static inline s32 acquire_cached_texture(void *owner, u32 mode,
                                         const RenderTextureBindRecordToEntryTexture *texture, s32 *out_index)
{
    return render_texture_acquire_record(owner, mode, texture->format, out_index);
}

static inline s32 texture_uses_palette(const RenderTextureBindRecordToEntryTexture *texture)
{
    return render_texture_format_is_palettised(texture->format);
}

/* Binds cache record *out_index to object->bindings[binding_index]. Returns 1
 * when render_texture_acquire_record found an existing record, 0 after creating a new one, and
 * -1 when the lookup or the creation fails. */
s32 render_texture_bind_record_to_entry(RenderTextureBindRecordToEntryObject *object, u32 binding_index, void *owner,
                u32 mode, RenderTextureBindRecordToEntryTexture *texture, s32 *out_index)
{
    RenderTextureBindRecordToEntrySlot *slot;
    RenderTextureBindRecordToEntryRecord *record;
    s32 result;
    s32 status;
    s32 palette;

    const s32 lookup_result = acquire_cached_texture(owner, mode, texture, out_index);

    switch (lookup_result) {
    case -1:
        return -1;
    case 0:
        result = render_texture_take_free_record(&record, &slot);
        if (result < 0) {
            result = -1;
        } else {
            record->slot = slot;
            status = render_texture_build_new_record(record, texture);
            if (status != 1) {
                record->slot = 0;
                result = -1;
            } else {
                if (owner != (void *)-1) {
                    record->slot->owner = owner;
                }
                palette = texture_uses_palette(texture);
                if (palette) {
                    record->mode = mode;
                } else {
                    record->mode = -1;
                }
                render_texture_pack_hardware_words(record);
                record->references = 1;
                record->slot->references = 1;
                render_texture_live_count++;
            }
        }
        *out_index = result;
        if (*out_index < 0) {
            return -1;
        }
        bind_record(object, binding_index, *out_index);
        return 0;
    case 1:
        bind_record(object, binding_index, *out_index);
        return 1;
    default:
        return -1;
    }
}
