extern int DVDGetDriveStatus(void);
extern int loader_drive_status;

/* Caches DVDGetDriveStatus() in loader_drive_status. */
void loader_cache_drive_status(void) {
    loader_drive_status = DVDGetDriveStatus();
}
