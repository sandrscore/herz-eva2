#ifndef FREE_IM_TRACE_H
#define FREE_IM_TRACE_H

/* Debug trace of the script calls: name(arguments). */
static inline void im_trace(int on, const char *name, const char *fmt, ...)
{
    hh_va_list ap;

    if (on) {
        func_001433A8("%s(", name);
        __builtin_stdarg_start(ap, fmt);
        func_001C0FA0(fmt, ap);
        func_001433A8(")\n");
    }
}

#endif
