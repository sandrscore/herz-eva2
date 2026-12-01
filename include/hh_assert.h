#ifndef HH_ASSERT_H
#define HH_ASSERT_H
/* hahig assert globals (addresses from the ELF) and printf-style reporter 0x134b58. */
extern const char *D_0021583C; /* file */
extern int         D_00215840; /* line */
extern const char *D_00215844; /* function */
extern const char *D_00215848; /* expression */
extern int func_00134B58(const char *fmt, ...);

#define FALSE 0
#define TRUE 1
/* Expression form; `return HH_ASSERTMSG(...)` produces the tail call seen in stubs. */
#define HH_ASSERTMSG(e, msg) \
    ((e) ? 0 : (D_00215848 = #e, D_00215844 = __FUNCTION__, D_0021583C = __FILE__, \
                D_00215840 = __LINE__, func_00134B58 msg))
#endif
