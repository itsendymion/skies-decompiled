typedef signed int s32;

extern s32 texture_stream_buffer_size;
extern s32 texture_stream_buffer;

/* Returns the DVD stream buffer pointer (texture_stream_buffer) and its capacity
   (texture_stream_buffer_size), as used by texture_list_load_gvr. */
void texture_load_stream_buffer(s32* out_a4, s32* out_a0) {
    *out_a0 = texture_stream_buffer_size;
    *out_a4 = texture_stream_buffer;
}
