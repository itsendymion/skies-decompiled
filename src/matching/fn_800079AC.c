typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct TextureListLoadGvrUnkEntry {
    void* field_0;
    u32 field_4;
    void* field_8;
} TextureListLoadGvrUnkEntry;

typedef struct TextureListLoadGvrUnk {
    TextureListLoadGvrUnkEntry* entries;
    u32 count;
} TextureListLoadGvrUnk;

typedef struct TextureListLoadGvrUnkInfo {
    u32 field_0;
    u16 field_4;
    u16 field_6;
} TextureListLoadGvrUnkInfo;

typedef struct TextureListLoadGvrUnkCacheResource {
    u8 pad_0[0x18];
    void* field_18;
    u8 pad_1C[4];
    void* field_20;
} TextureListLoadGvrUnkCacheResource;

typedef struct TextureListLoadGvrUnkCacheEntry {
    u8 pad_0[0xC];
    TextureListLoadGvrUnkCacheResource* field_C;
    u8 pad_10[8];
} TextureListLoadGvrUnkCacheEntry;

extern s32 texture_cache_error[];
extern TextureListLoadGvrUnkCacheEntry* texture_record_table;
extern char texture_file_directory[];
extern const char gvr_path_suffix_a[5];
extern const char gvr_path_suffix_b[5];

extern void render_texture_clear_error(TextureListLoadGvrUnk* arg0);
extern s32 render_texture_resolve_shared_entry(TextureListLoadGvrUnk* arg0, u32 arg1, void** arg2, u32* arg3);
extern char* render_texture_file_name(char* dst, void* resource, const char* suffix);
extern char* fn_8025F120(char* dst, const char* src);
extern char* fn_8025F0B0(char* dst, const char* src);
extern s32 stream_file_open(char* path);
extern s32 stream_file_length(u32* out_value);
extern void texture_load_stream_buffer(s32* out_a4, s32* out_a0);
extern s32 stream_file_read_waiting(void* arg0, u32 arg1);
extern void stream_file_close(void);
extern void* render_texture_walk_to_header(TextureListLoadGvrUnkInfo* arg0, void** arg1, void* arg2);
extern s32 render_texture_bind_record_to_entry(TextureListLoadGvrUnk* arg0, u32 arg1, void* arg2, u32 arg3, TextureListLoadGvrUnkInfo* arg4, s32* arg5);
extern void render_texture_release_record_by_index(s32 arg0);

s32 texture_list_load_gvr(TextureListLoadGvrUnk* arg0, u32 arg1) {
    u32 local20;
    void* local1C;
    void* local18;
    u32 local14;
    s32 local10;
    void* localC;
    s32 local8;
    TextureListLoadGvrUnkInfo local24;
    char path_b[0x100];
    char path_a[0x100];
    TextureListLoadGvrUnkCacheResource* resource;
    s32 result;

    render_texture_clear_error(arg0);
    result = render_texture_resolve_shared_entry(arg0, arg1, &local18, &local14);
    if (result != 0) {
        return result;
    }

    render_texture_file_name(path_a, arg0->entries[arg1].field_0, gvr_path_suffix_a);
    fn_8025F120(path_b, texture_file_directory);
    fn_8025F0B0(path_b, path_a);
    if (stream_file_open(path_b) < 0) {
        render_texture_file_name(path_a, arg0->entries[arg1].field_0, gvr_path_suffix_b);
        fn_8025F120(path_b, texture_file_directory);
        fn_8025F0B0(path_b, path_a);
        if (stream_file_open(path_b) < 0) {
            texture_cache_error[2] = 2;
            return -1;
        }
    }

    stream_file_length(&local20);
    texture_load_stream_buffer((s32*)&localC, &local8);
    if (local8 < (s32)local20) {
        stream_file_close();
        return -1;
    }

    if (stream_file_read_waiting(localC, 0x20) < 0) {
        stream_file_close();
        texture_cache_error[2] = 5;
        return -1;
    }

    if (render_texture_walk_to_header(&local24, &local1C, localC) == 0) {
        return -1;
    }

    if (*(u32*)localC != 0x47434958) {
        goto fail_magic;
    }

    if (local18 != (void*)-1) {
        local1C = local18;
    }

    result = render_texture_bind_record_to_entry(arg0, arg1, local1C, local14, &local24, &local10);
    if (result != 0) {
        return result;
    }

    resource = texture_record_table[local10].field_C;
    if (stream_file_read_waiting(resource->field_20, (u32)resource->field_18) >= 0) {
        goto success;
    }
    stream_file_close();
    render_texture_release_record_by_index(local10);
    arg0->entries[arg1].field_4 &= 0xFFDFFFFF;
    arg0->entries[arg1].field_8 = 0;
    texture_cache_error[2] = 8;
    return -1;

success:
    stream_file_close();
    goto return_one;

fail_magic:
    return -1;

return_one:
    return 1;
}
