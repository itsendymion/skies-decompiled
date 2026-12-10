extern int loader_drive_status;

/* Returns the cached DVD drive status (refreshed by loader_cache_drive_status). */
int loader_cached_drive_status(void) {
    return loader_drive_status;
}
