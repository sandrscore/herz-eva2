#include "common.h"


#ifndef NULL
#define NULL 0
#endif

/* Assert reporter with an optional printf-style message. Debug flag 1 prints it and stops;
 * flag 0x1000 shows it in a message box forever. */
typedef __builtin_va_list hh_va_list;

extern int D_001D3910;                                          /* debug flags */
extern int func_001433A8(const char *fmt, ...);                 /* printf */
extern int func_001C0FA0(const char *fmt, hh_va_list ap);       /* vprintf */
extern int func_001C0FC8(char *buf, const char *fmt, hh_va_list ap);  /* vsprintf */
extern void func_001052A8(void);
extern char *func_00150308(void);                               /* message buffer */
extern char *func_001507C8(char *d, const char *fmt, ...);      /* sprintf, returns the end */
extern void func_0014FC38(const char *s);                       /* message box */

void func_001501B0(const char *expr, const char *file, int line, const char *fmt, ...)
{
    hh_va_list ap;
    char *buf;
    char *p;

    if (D_001D3910 & 1) {
        func_001433A8("assertion: %s\n%s:(%d)\n", expr, file, line);
        if (fmt != NULL) {
            __builtin_stdarg_start(ap, fmt);
            func_001C0FA0(fmt, ap);
        }
    } else if (D_001D3910 & 0x1000) {
        buf = func_00150308();
        p = func_001507C8(buf, "assertion: %s\n%s:(%d)\n", expr, file, line);
        if (fmt != NULL)
            func_001C0FC8(p, fmt, ap);      /* the original never starts ap here */
        while (1)
            func_0014FC38(buf);
    }
    func_001052A8();
    *(int *)0 = 0;
}
