/* Matches only with the unused 16-byte local, which enlarges the frame as in the original. */
struct Dent { int id; int base; int xx8; char name[3][0x20]; };
struct DentT { struct Dent e[12]; };
struct Dseq { int id; int x4, x8, xC; };
struct DseqT { struct Dseq e[12]; };
static inline void btNoteSet1(HHObject *o, void (*f)(HHObject *, void *, int, int))
{
    if (o->note_func != NULL) {
        func_001433A8("[警告] イベント処理コールバックを上書きします。\n");
    }
    o->note_func = f;
}
static inline void lightsOff(HHObject *o)
{
    func_0011E130(*(HHModel **) o->work, 0, NULL);
    func_0011E130(*(HHModel **) o->work, 1, NULL);
    func_0011E130(*(HHModel **) o->work, 2, NULL);
    func_0011E130(*(HHModel **) o->work, 3, NULL);
}
struct Two { int a, b; };
void func_battle_01F26C30(BtDemotInfo *arg0)
{
    int unused[4];  /* never used */
    int id;
    HHObject *ewe0, *evab, *evd0, *ewe1, *muz0, *muz1;
    HHObject *o, *st, *ed, *eva0, *eva1, *efp, *p, *ang;
    int i, j, r;
    D_001D8140 = 1;
    D_001D7DA8 = 1;
    D_battle_01F79788 = arg0->x28;
    D_battle_01F79CC8 = 1;
    D_battle_01F79CC4 = arg0;
    for (i = 0; i < 8; i++) {
        D_battle_01F79748[i] = -1;
        D_battle_01F79768[i] = -1;
    }
    id = 0;
    ((struct Two *) D_battle_01F79790)->a = ((struct Two *) D_battle_01F79790)->b = 0;
    hhLightColorRGBSet(*(HHLight **) ((char *) func_00139138() + 0x10), 0.16999999f, 0.16999999f, 0.13999999f);
    for (i = 0; i < 12; i++) {
        if (((struct DentT *) D_battle_01F5FB70)->e[i].id == *(int *) &arg0->x14) {
            D_battle_01F7972C = ((struct DentT *) D_battle_01F5FB70)->e[i].xx8;
            id = ((struct DentT *) D_battle_01F5FB70)->e[i].base;
            break;
        }
    }
    if (*(int *) &arg0->x14 == 0xF && arg0->xC == 0x10) {
        id = 0xE01000;
    }
    if (*(int *) &arg0->x14 != 0 && arg0->xC == 0x24) {
        if (func_00114AF0(((arg0->x0 * 16 + 0xE1A000) & 0xFFFFFF) | 0x11000000) > 0) {
            id = 0xE1A000;
        }
    }
    if (arg0->x0 == 0x14 && arg0->xC == 0x24) {
        id = 0xE1A000;
    }
    if (arg0->x0 == 0x48 && arg0->x18 == 2) {
        arg0->x0 = 0x55;
    }
    if (arg0->x0 == 0x41 && arg0->x18 == 1) {
        arg0->x0 = 0x56;
    }
    func_0013C838(0xFFFFFF);
    func_0013C858(200.0f, 5000.0f);
    func_001433A8("scene %d %d %d \n", arg0->x0, arg0->x4, arg0->x8);
    id += (arg0->x0 * 2 + arg0->x4) * 8;
    if (arg0->x8 == -1) {
        r = func_0010CC00(3);
    } else {
        r = arg0->x8;
    }
    if (arg0->x0 == 0x28) {
        if (arg0->x18 != 0) {
            id += 0x2C0;
        }
        if (arg0->x18 == 0 && *(int *) &arg0->x14 == 0xF) {
            id += 0x2C0;
        }
    }
    if (func_00114AF0(((id + r) & 0xFFFFFF) | 0x11000000) == -1) {
        r = 0;
    }
    id += r;
    if (func_00114AF0((id & 0xFFFFFF) | 0x11000000) == -1) {
        id -= 8;
    }
    for (i = 2; i >= 0; i--) {
        ((HHObject **) &D_battle_01F79708)[i] = NULL;
    }
    if (arg0->x0 == 0x14 && arg0->x8 == 0) {
        for (i = 2; i >= 0; i--) {
            if (arg0->x18 == 0) {
                o = hhObjectGetByID(id + i);
                ((HHObject **) &D_battle_01F79708)[i] = o;
                o->userparam = (void *) ((i + 1) % 3);
                btNoteSet1(o, (void (*)(HHObject *, void *, int, int)) func_battle_01F25F10);
                ((HHObject **) &D_battle_01F79708)[i]->notemask |= 1;
            } else if (i < 2) {
                o = hhObjectGetByID(id + i);
                ((HHObject **) &D_battle_01F79708)[i] = o;
                o->userparam = (void *) ((i + 1) % 2);
                btNoteSet1(o, (void (*)(HHObject *, void *, int, int)) func_battle_01F25F10);
                ((HHObject **) &D_battle_01F79708)[i]->notemask |= 1;
            }
        }
    } else if (arg0->x0 == 0x31) {
        for (i = 1; i >= 0; i--) {
            o = hhObjectGetByID(id + i);
            ((HHObject **) &D_battle_01F79708)[i] = o;
            o->userparam = (void *) ((i + 1) % 2);
            btNoteSet1(o, (void (*)(HHObject *, void *, int, int)) func_battle_01F25F10);
            ((HHObject **) &D_battle_01F79708)[i]->notemask |= 1;
        }
    } else {
        o = hhObjectGetByID(id);
        D_battle_01F79708 = o;
        btNoteSet1(o, (void (*)(HHObject *, void *, int, int)) func_battle_01F25F10);
        D_battle_01F79708->notemask |= 1;
    }
    if (arg0->x0 == 0x28 && arg0->x18 != 0) {
        o = hhObjectNodeFindByName(D_battle_01F79708, "MAP2");
        if (o != NULL) {
            if (arg0->x18 == 1) {
                func_00135B10(o, 0x908000);
            } else if (arg0->x18 == 2) {
                func_00135B10(o, 0x909000);
            } else {
                D_00215848 = "FALSE";
                D_00215844 = "btDemoPlay";
                D_0021583C = "btdemo.c";
                D_00215840 = 0x56A;
                func_00134B58("無効なマップID(%d)を指定しました。");
            }
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 1);
        }
    }
    for (i = 0; i < 3; i++) {
        if (((HHObject **) &D_battle_01F79708)[i] == NULL) {
            continue;
        }
        ewe0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EWE0");
        eva0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVA0");
        evab = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVAB");
        evd0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVD0");
        ewe1 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EWE1");
        eva1 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVA1");
        muz0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MUZ0");
        muz1 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MUZ1");
        efp = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EFP0");
        if (arg0->x0 == 0x46) {
            st = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "ANG0");
            o = (*(HHObject **) st->work);
            do {
                if (o->objtype == 0x4F4D) {
                    hhModelZWriteEnableSet((HHModel *) o, 0);
                }
                o = func_00122A38(o);
            } while (o != (*(HHObject **) st->work));
        }
        if (arg0->x28 != 0 && evab != NULL) {
            eva0 = evab;
            evab = NULL;
        }
        if (efp != NULL) {
            o = (*(HHObject **) efp->work);
            do {
                hhObjectDrawPrioSet(o, 0x7D);
                o = func_00122A38(o);
            } while (o != (*(HHObject **) efp->work));
        }
        if (arg0->x0 == 0x3E) {
            ed = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EFP1");
            if (ed != NULL) {
                o = (*(HHObject **) ed->work);
                do {
                    hhObjectDrawPrioSet(o, 0x7D);
                    if (o->objtype == 0x4F4D) {
                        hhModelZTestEnableSet((HHModel *) o, 0);
                    }
                    o = func_00122A38(o);
                } while (o != (*(HHObject **) ed->work));
            }
        }
        if (eva0 != NULL && arg0->x0 != 0x30) {
            if (arg0->xC == 1) {
                func_00135B10(eva0, 0x801000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            } else if (arg0->xC == 2) {
                func_00135B10(eva0, 0x802000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            } else if (arg0->xC == 3) {
                func_00135B10(eva0, 0x804000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe0 != NULL) {
                        func_00135B10(ewe0, 0xA01000);
                    }
                }
            } else if (arg0->xC == 4) {
                func_00135B10(eva0, 0x806000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            } else if (arg0->xC == 5) {
                func_00135B10(eva0, 0x808000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            } else if (arg0->xC == 36) {
                func_00135B10(eva0, 0x81A000);
                (*(HHObject **) eva0->work)->i100 = 0x800000;
            }
        }
        if (eva1 != NULL) {
            if (arg0->x10 == 1) {
                func_00135B10(eva1, 0x801000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe1 != NULL) {
                        func_00135B10(ewe1, 0xA00000);
                    }
                }
            } else if (arg0->x10 == 2) {
                func_00135B10(eva1, 0x802000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe1 != NULL) {
                        func_00135B10(ewe1, 0xA00000);
                    }
                }
            } else if (arg0->x10 == 3) {
                func_00135B10(eva1, 0x804000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
            } else if (arg0->x10 == 4) {
                func_00135B10(eva1, 0x806000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe1 != NULL) {
                        func_00135B10(ewe1, 0xA00000);
                    }
                }
            } else if (arg0->x10 == 5) {
                func_00135B10(eva1, 0x808000);
                (*(HHObject **) eva1->work)->i100 = 0x800000;
                if (arg0->x0 == 8  ||  arg0->x0 == 9) {
                    if (ewe1 != NULL) {
                        func_00135B10(ewe1, 0xA00000);
                    }
                }
            }
        }
        if (evab != NULL) {
            (*(HHObject **) evab->work)->i100 = 0x800000;
        }
        if (evd0 != NULL) {
            eva0 = evd0;
            if (arg0->xC == 1) {
                func_00135B10(eva0, 0xA14000);
            } else if (arg0->xC == 2) {
                func_00135B10(eva0, 0xA13000);
            } else if (arg0->xC == 3) {
                func_00135B10(eva0, 0xA15000);
            } else if (arg0->xC == 4) {
                func_00135B10(eva0, 0xA1C000);
            } else if (arg0->xC == 5) {
                func_00135B10(eva0, 0xA1D000);
            } else if (arg0->xC == 36) {
                func_00135B10(eva0, 0xA1E000);
            }
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MAP0");
        if (o != NULL) {
            if (arg0->x18 == 0) {
                func_00135B10(o, 0x906000 + (arg0->x2C << 16));
            } else if (arg0->x18 == 1) {
                func_00135B10(o, 0x904000 + (arg0->x2C << 16));
            } else if (arg0->x18 == 2) {
                func_00135B10(o, 0x90A000 + (arg0->x2C << 16));
            } else {
                D_00215848 = "FALSE";
                D_00215844 = "btDemoPlay";
                D_0021583C = "btdemo.c";
                D_00215840 = 0x619;
                func_00134B58("無効なマップID(%d)を指定しました。");
            }
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 1);
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MAP1");
        if (o != NULL) {
            if (arg0->x18 == 2) {
                func_00135B10(o, 0x90C000 + (arg0->x2C << 16));
            } else {
                func_00135B10(o, 0x902000 + (arg0->x2C << 16));
            }
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 0);
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MAP2");
        if (o != NULL) {
            func_00135B10(o, 0x903000 + (arg0->x2C << 16));
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 1);
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "MAP3");
        if (o != NULL) {
            func_00135B10(o, 0x908000 + (arg0->x2C << 16));
            lightsOff(o);
            func_0011F1A0((HHModel *) (*(HHObject **) o->work), 1);
        }
        if (arg0->x0 == 0x36) {
            func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF004);
            func_0013C838(0x649696);
            func_0013C858(200.0f, 10000.0f);
        } else if (*(int *) &arg0->x14 == 0x1D) {
            func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF002);
            func_0013C838(0);
            func_0013C858(200.0f, 80000.0f);
        } else if (arg0->x0 == 0x14 && ((arg0->x8 == 0 && i == 1)  ||  arg0->x8 == 1)) {
            func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF006);
            func_0013C838(0xFFFFFF);
            func_0013C858(200.0f, 5000.0f);
        } else if (arg0->x0 == 0x14 && ((arg0->x8 == 0 && i == 0)  ||  (arg0->x8 != 2 && arg0->x8 != 0))) {
            func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF003);
            func_0013C838(0xFFFFFF);
            func_0013C858(200.0f, 5000.0f);
        } else {
            switch (arg0->x2C) {
            case 0:
                func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF000);
                func_0013C838(0xFEFEFE);
                func_0013C858(200.0f, 7000.0f);
                break;
            case 1:
                func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF001);
                func_0013C838(0x5AB4E6);
                func_0013C858(200.0f, 12000.0f);
                break;
            case 2:
                func_00127490(((HHObject **) &D_battle_01F79708)[i], 0xEFF005);
                func_0013C838(0x1E1E1E);
                func_0013C858(1000.0f, 5000.0f);
                break;
            }
        }
        for (j = 0; j < 12; j++) {
            if (arg0->x0 == ((struct DseqT *) &D_battle_01F60308)->e[j].id) {
                st = NULL;
                ed = NULL;
                o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EWE0");
                if (o != NULL) {
                    st = hhObjectNodeFindByName((*(HHObject **) o->work), "ZST0");
                    ed = hhObjectNodeFindByName((*(HHObject **) o->work), "ZED0");
                }
                if (st == NULL  ||  ed == NULL) {
                    o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "AWE1");
                    if (o != NULL) {
                        st = hhObjectNodeFindByName((*(HHObject **) o->work), "ZST0");
                        ed = hhObjectNodeFindByName((*(HHObject **) o->work), "ZED0");
                    }
                }
                if (st == NULL  ||  ed == NULL) {
                    o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "AWE0");
                    if (o != NULL) {
                        st = hhObjectNodeFindByName((*(HHObject **) o->work), "ZST0");
                        ed = hhObjectNodeFindByName((*(HHObject **) o->work), "ZED0");
                    }
                }
                if (st != NULL && ed != NULL) {
                    func_battle_01F25408(0, (int) st, (int) ed);
                }
                st = NULL;
                ed = NULL;
                o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EWE1");
                if (o != NULL) {
                    st = hhObjectNodeFindByName((*(HHObject **) o->work), "ZST0");
                    ed = hhObjectNodeFindByName((*(HHObject **) o->work), "ZED0");
                }
                if (st != NULL && ed != NULL) {
                    func_battle_01F25408(1, (int) st, (int) ed);
                }
                break;
            }
        }
        func_00127490(((HHObject **) &D_battle_01F79708)[i], id + i);
        if (eva0 == NULL) {
            eva0 = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "EVAC");
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "LI00");
        if (o != NULL) {
            if (eva0 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva0->work), 0, o);
            }
            if (eva1 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva1->work), 0, o);
            }
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "LI01");
        if (o != NULL) {
            if (eva0 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva0->work), 1, o);
            }
            if (eva1 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva1->work), 1, o);
            }
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "LI02");
        if (o != NULL) {
            if (eva0 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva0->work), 2, o);
            }
            if (eva1 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva1->work), 2, o);
            }
        }
        o = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "LI03");
        if (o != NULL) {
            if (eva0 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva0->work), 3, o);
            }
            if (eva1 != NULL) {
                func_0011E130((HHModel *) (*(HHObject **) eva1->work), 3, o);
            }
        }
        if (eva0 != NULL && ewe0 != NULL && (*(HHObject **) ewe0->work) != NULL && arg0->x0 != 0x2F) {
            p = func_001214A8((*(HHObject **) eva0->work), (*(HHObject **) ewe0->work)->id);
            if (p != NULL) {
                func_001214E0((*(HHObject **) ewe0->work), p);
            }
            if (muz0 != NULL && (*(HHObject **) muz0->work) != NULL) {
                p = func_001214A8((*(HHObject **) ewe0->work), 0x65);
                if (p != NULL) {
                    func_001214E0((*(HHObject **) muz0->work), p);
                }
            }
        }
        if (eva1 != NULL && ewe1 != NULL && (*(HHObject **) ewe1->work) != NULL && arg0->x0 != 0x2F) {
            p = func_001214A8((*(HHObject **) eva1->work), (*(HHObject **) ewe1->work)->id);
            if (p != NULL) {
                func_001214E0((*(HHObject **) ewe1->work), p);
            }
            if (muz1 != NULL && (*(HHObject **) muz1->work) != NULL) {
                p = func_001214A8((*(HHObject **) ewe1->work), 0x65);
                if (p != NULL) {
                    func_001214E0((*(HHObject **) muz1->work), p);
                }
            }
        }
        if (arg0->x24 == 0) {
            {
                HHObject *c = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "CAB0");
                if (c != NULL) {
                    hhObjectDestroy(c);
                }
            }
            {
                HHObject *c = hhObjectNodeFindByName(((HHObject **) &D_battle_01F79708)[i], "CAB1");
                if (c != NULL) {
                    hhObjectDestroy(c);
                }
            }
        }
        func_battle_01F26A10((int) ((HHObject **) &D_battle_01F79708)[i], (int) arg0);
        func_battle_01F26958(((HHObject **) &D_battle_01F79708)[i]);
    }
    if (arg0->x0 == 0x14 && arg0->x8 == 0) {
        func_0013C838(0xFFFFFF);
        func_0013C858(200.0f, 5000.0f);
    }
    for (i = 0; i < 3; i++) {
        if (((HHObject **) &D_battle_01F79708)[i] != NULL) {
            func_00127710(((HHObject **) &D_battle_01F79708)[i]);
        }
    }
    func_00127648(D_battle_01F79708);
    D_battle_01F79740 = arg0->x0;
    {
        HHObject *c = func_001171F8((void (*)(HHObject *, void *)) func_battle_01F25838, NULL, NULL);
        D_battle_01F79734 = (int) c;
        hhObjectUpdatePrioSet(c, 0xC0);
    }
    D_battle_01F603D4 = -1;
    func_001213D8(D_battle_01F79708, 1);
    if (arg0->x0 == 0x14 && arg0->x8 == 1) {
        D_battle_01F79738 = func_001171F8((void (*)(HHObject *, void *)) func_battle_01F255E8, NULL, D_battle_01F79708);
    } else {
        D_battle_01F79738 = NULL;
    }
    D_battle_01F79714 = 1;
    D_battle_01F603D8 = 0;
}


