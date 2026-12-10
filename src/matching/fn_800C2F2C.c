extern void discovery_archive_load(void* object);

/* Starts loading the discovery resources (script_cmd_hakken phase 0).
 * discovery_archive_load takes no parameters, so the forwarded pointer is ignored. */
void discovery_resources_start_load(void* object) {
    discovery_archive_load(object);
}
