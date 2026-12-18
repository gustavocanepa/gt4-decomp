extern char D_00645570[];
extern int network__readWordAt0xBA8(void *);

int online__passAddress0x645570AsArg0ToReadWordAt0xBA8(void)
{
    return network__readWordAt0xBA8(D_00645570);
}
