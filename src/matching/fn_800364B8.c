extern int battle_command_allocate_payload(void *entry);
extern int battle_command_allocate_payload_second(void *entry);

int battle_entry_status_or_create(void *entry) {
    int result = battle_command_allocate_payload(entry);

    if (result == 0) {
        result = battle_command_allocate_payload_second(entry);
    }
    return result;
}
