#ifndef HH_ASSERT_H
#define HH_ASSERT_H
/* Assert globals filled before the reporter runs (addresses from the ELF). */
extern const char *D_0021583C; /* file */
extern int         D_00215840; /* line */
extern const char *D_00215844; /* function */
extern const char *D_00215848; /* expression */
extern void FUN_00134b58(const char *fmt, ...);

#define FALSE 0
#define TRUE 1
#define HH_ASSERT(expr, args) \
    do { if (!(expr)) { D_0021583C = __FILE__; D_00215840 = __LINE__; \
        D_00215844 = __FUNCTION__; D_00215848 = #expr; FUN_00134b58 args; } } while (0)
#endif
