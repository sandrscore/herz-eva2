#ifndef FVMENU_H
#define FVMENU_H

struct MenuNotice {
    int id, state, frame;
    int window, sprite, last_im;
};

extern void func_free_01F757C0(MenuNotice *notice);
extern void func_free_01F75828(MenuNotice *notice);

#endif
