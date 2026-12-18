extern char MADHOC__SymbolMap[];
extern int adhoc__readWordAt0x40(void *);

int adhoc__passAddress0x61A100AsArg0ToReadWordAt0x40(void)
{
    return adhoc__readWordAt0x40(MADHOC__SymbolMap);
}
