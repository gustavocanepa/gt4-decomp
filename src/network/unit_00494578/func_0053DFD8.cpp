/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "address_session.h"

extern "C" int func_00538BF8(void **block, unsigned long size) throw();
extern "C" int func_00538C68(void **block) throw();

/* Creates a session: allocates it and its owner record, reads this host's address into `local` and
 * stores the caller's word and port. Returns 0, 2 for a null `out` or a zero word, or the error of
 * the allocator or of the address query; nothing stays allocated after an error. */
extern "C" int func_0053DFD8(Session **out, NetSocket *socket, int localPort) {
 int status=2;
 Session *session=0;
 int error;
 if(out==0) return status;
 *out=0;
 if(socket==0) return status;
 status=func_00538BF8((void **)&session,sizeof(Session));
 if(status) return status;
 error=func_00538BF8((void **)&session->owner,sizeof(SessionOwner));
 if(error!=0) {
  func_00538C68((void **)&session);
  return error;
 }
 {
  status=D_0064B4B0->queryFirst(&session->local);
  error=status;
  if(error==0) goto success;
  func_00538C68((void **)&session->owner);
 }
 func_00538C68((void **)&session);
 return error;
success:
 session->localPort=localPort;
 session->socket=socket;
 *out=session;
 return status;
}
