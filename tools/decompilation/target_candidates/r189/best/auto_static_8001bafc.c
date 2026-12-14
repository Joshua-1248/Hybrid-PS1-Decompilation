/* Candidate: CD event processing, reconstructed from the JP code. */
extern int busy, state, result, completed;
extern void (*callback)(int);
extern char error_message[];
extern int auto_leaf_80081b6c(void), auto_func_8001c3f0(void), auto_func_8001c5d8(void);
extern void auto_leaf_80081cf0(int);
extern char *CdComstr(int);
extern int libapi_printf(const char *,...);
void auto_static_8001bafc(int event, unsigned char *status) {
 int mode, cmd, value; void (*cb)(int);
 if(busy) return;
 busy=1; mode=state;
 if(mode==2) {
  switch(event&255) {
   case 1:
    cmd=auto_leaf_80081b6c();
    if(cmd==mode) break;
    if(cmd!=6) goto error;
    if(!(*status&0x15) && !auto_func_8001c3f0()) break;
    value=auto_func_8001c5d8();
    if(value) {
     auto_leaf_80081cf0(0); state=0; cb=callback; result=value;
     if(cb) cb(value); callback=0; completed=1;
    }
    break;
   case 5:
    cmd=auto_leaf_80081b6c();
    if(cmd!=mode && cmd!=6) goto error;
    value=auto_func_8001c5d8();
    if(value) {
     auto_leaf_80081cf0(0); state=0; cb=callback; result=value;
     if(cb) cb(value); callback=0; completed=1;
    }
    break;
   error:
    libapi_printf(error_message,CdComstr(auto_leaf_80081b6c()&255));
    auto_leaf_80081cf0(0); state=0; cb=callback; result=-6;
    if(cb) cb(-6); callback=0; completed=1;
  }
 }
 busy=0;
}
