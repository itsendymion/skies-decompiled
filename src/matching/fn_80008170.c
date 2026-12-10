extern void* stream_file_info;
extern void fn_8023A8E0(void* object);

/* Closes the shared DVD stream file (file-info block stream_file_info). */
void stream_file_close(void) {
    fn_8023A8E0(stream_file_info);
}
