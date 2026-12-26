/* UPnP request starter for 'GetExternalIPAddress' (string D_006C41A0 sent through func_0053C2F0 with an empty argument string): same guards as its siblings (2 null, 0xD6DA busy, 0x64 refused); on success enters state 5, starts the inner object and stores arg2 (completion) and arg1 (number) in it. */
#include "address_session.h"
extern char D_006C41A0[];
extern char D_006C40D8[];
extern "C" int func_0053C2F0(Session *, char *, char *) throw();
extern "C" int func_0053E8D0(Session *gateway, int number, ExternalAddressCallback completion) {
 if (gateway == 0) return 2;
 if (gateway->state != 0) return 0xD6DA;
 if (completion == 0) return 2;
 if (func_0053EF68(gateway) != 0) return 0x64;
 int status = func_0053C2F0(gateway, D_006C41A0, D_006C40D8);
 if (status == 0) {
  gateway->state = SESSION_EXTERNAL_ADDRESS;
  func_0053A878(&gateway->owner->timer);
  SessionOwner *inner = gateway->owner;
  inner->externalAddressResult = completion;
  inner->mode = number;
 }
 return status;
}
