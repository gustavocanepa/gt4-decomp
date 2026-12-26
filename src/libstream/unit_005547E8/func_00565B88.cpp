/* Registers the transmit-completion callback and its opaque argument. */
struct PortCallback {
    char pad[0x1C];
    void (*entry)(void *);
    void *argument;
};
extern "C" void func_00565B88(void *port, void (*entry)(void *), void *argument) {
    PortCallback *self = (PortCallback *)port;
    self->entry = entry;
    self->argument = argument;
}
