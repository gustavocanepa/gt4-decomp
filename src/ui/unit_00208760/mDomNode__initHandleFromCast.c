struct Q { int a, b, c, d; };
extern void RefHandle__initRetained_00309348(void *, struct Q *);
extern void mDomNode__tryAssignHandle(void *, int);
void mDomNode__initHandleFromCast(void *p, int v)
{
    struct Q q;
    q.a = 0;
    RefHandle__initRetained_00309348(p, &q);
    mDomNode__tryAssignHandle(p, v);
}
