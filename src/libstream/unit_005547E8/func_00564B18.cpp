/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Constructor of a packet merger (its packet() is func_00564C10): binds it to the pair of packet
   sources with the given index, one from each of the two source tables, and marks both as not
   having delivered anything yet. func_00565148 builds one merger per index. Classes without known
   names are named after their constructor or vtable so the references resolve (tools/symbols.py). */
struct PacketHeader { unsigned short length, type; };
struct PacketBuffer { PacketHeader header; unsigned short data[0x55]; };

class func_0055F4B0 {
public:
    func_0055F4B0();
    virtual ~func_0055F4B0();
    virtual PacketBuffer packet();
};

class FirstSource : public func_0055F4B0 {
public:
    virtual ~FirstSource();
    char pad4[0xA4];
};

/* Constructed by func_00566388. */
class SecondSource : public func_0055F4B0 {
public:
    virtual ~SecondSource();
    char pad4[0x68];
};

extern FirstSource D_0064C728[];
extern SecondSource D_006551B8[];

class D_00689C38 : public func_0055F4B0 {
public:
    D_00689C38(int index);
    virtual ~D_00689C38();
    virtual PacketBuffer packet();

    func_0055F4B0 &first;
    func_0055F4B0 &second;
    int hasFirst;
    int hasSecond;
};

D_00689C38::D_00689C38(int index)
    : first(D_0064C728[index]), second(D_006551B8[index]), hasFirst(0), hasSecond(0)
{
}
