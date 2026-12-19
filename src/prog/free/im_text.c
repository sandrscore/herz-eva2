#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Texts of the running event. */

#define TEXT_KEY(a, b, c) (((a) & 0xFF) + ((((c) & 0xFF) << 16) + (((b) & 0xFF) << 8)))

void func_free_01F03938(Im *im)
{
    if (im->kind)
        func_00168818(im, im->number);
}

void func_free_01F03968(Im *im)
{
    if (im->kind)
        func_001688F0(im);
}

char *func_free_01F03990(Im *im, int a, int b, int c)
{
    if (im->kind)
        return func_00168B18(im, TEXT_KEY(a, b, c));
    return NULL;
}

char *func_free_01F039D8(Im *im, int a, int b, int c)
{
    if (im->kind)
        return func_00168AC0(im, TEXT_KEY(a, b, c));
    return NULL;
}

void func_free_01F03A20(Im *im, char *word, char *repl)
{
    if (im->kind)
        func_001474A8(im->text.handle, word, repl);
}

/* Switch to another event's texts. */
void func_free_01F03A48(Im *im, int number)
{
    if (im->kind) {
        func_001688F0(im);
        func_00168818(im, number);
    }
}

char *func_free_01F03AA8(Im *im, int a, int b, int c)
{
    b = (b & 0xFF) << 8;
    c = (c & 0xFF) << 16;
    c += b;
    return func_00168B18(im, (a & 0xFF) + c);
}
