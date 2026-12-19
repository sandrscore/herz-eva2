#include "common.h"
#include "im.h"
#include "im_trace.h"

/* Event 238: asking the operator where someone is. */

const char *func_free_01F0D860(int cid)
{
    switch (cid) {
    case CP_SHINJI:
        return "サード・チルドレン";
    case CP_ASUKA:
        return "セカンド・チルドレン";
    case CP_REI:
        return "ファースト・チルドレン";
    case CP_GENDO:
        return "碇総司令";
    case CP_FUYUTSUKI:
        return "冬月副司令";
    case CP_RITSUKO:
        return "赤木博士";
    case CP_MAYA:
        return "伊吹二尉";
    case CP_HYUGA:
        return "日向二尉";
    case CP_AOBA:
        return "青葉二尉";
    case CP_KAJI:
        return "特殊監査部、加持リョウジ";
    case CP_HIKARI:
        return "洞木ヒカリ";
    case CP_KENSUKE:
        return "相田ケンスケ";
    case CP_KAWORU:
        return "フィフス・チルドレン";
    default:
        return "謎の人";
    case CP_MISATO:
        if (func_00164CA0(0xA01))
            return "葛城三佐";
        return "葛城一尉";
    case CP_TOJI:
        if (func_00164CA0(0xA09))
            return "フォース・チルドレン";
        return "鈴原トウジ";
    }
}

const char *func_free_01F0D9C8(int map)
{
    switch (map) {
    case 9:
        return "第１発令所";
    case 26:
        return "第七ケイジ";
    case 8:
        return "総司令公務室";
    case 10:
        if (func_00164CA0(0xA01))
            return "葛城三佐の執務室";
        return "葛城一尉の執務室";
    case 12:
        return "赤木博士の研究室";
    case 11:
        return "ネルフ内食堂";
    case 14:
    case 15:
        return "自動販売機コーナー";
    case 17:
        return "ネルフ大浴場";
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (func_00164CA0(0xA01))
            return "葛城三佐の自宅";
        return "葛城一尉の自宅";
    case 19:
    case 20:
    case 41:
        return "ファースト・チルドレン宅";
    case 23:
        return "市内のコンビニ";
    case 32:
        return "ネルフ施設内を移動中";
    case 21:
    case 22:
        if (func_00164CA0(0xA0D))
            return "第壱中学校";
    case 31:
        return "第３新東京市を移動中";
    case 33:
        return "自宅で待機中";
    case 34:
        return "ネルフ内宿舎で待機中";
    default:
        return "どこか";
    }
}

/* Acquaintances who are elsewhere. */
int func_free_01F0DB50(int cid, int *list)
{
    int i, n = 0;
    int map = func_free_01F4D128(cid);

    for (i = 1; i < CP_MAX; i++) {
        if (i != cid && i != CP_PENPEN && func_00167FA0(i) && !func_00167FB8(i) && func_001682D0(cid, i)
            && map != func_free_01F4D128(i)) {
            *list++ = i;
            n++;
        }
    }
    return n;
}

int func_free_01F0DC28(int cid)
{
    int list[20];
    int i, n, r;
    int title = func_0014C5D0(0x4000, 0x50, 8, 2, -1);
    int menu = func_0014DAB0(0x4000, 0xA0, 6, 8, -1);

    func_0014E258(menu, 4, 0);
    n = func_free_01F0DB50(cid, list);
    for (i = 0; i < n; i++) {
        int who = list[i];

        func_0014DCE0(menu, who, func_001695D8(0, who));
    }
    func_0014C670(title, "所在を確認");
    func_0014CC18(title, 2);
    func_0014E6B0(menu, 2);
    r = func_0014DDF8(menu, 0);
    func_0014DC50(menu);
    func_0014C610(title);
    return r;
}

/* Put cid's whereabouts into "$p"; returns the message. */
int func_free_01F0DD48(Im *im, int cid, int me)
{
    int map;

    if (func_00166B80(cid) == 2 && func_00166BC8(cid) == 1) {
        func_free_01F03A20(im, "$p", "中央病院に入院中");
        return 3;
    }
    map = func_free_01F4D128(cid);
    switch (map) {
    case 10:
        if (func_free_01F4D128(me) == 27) {
            func_free_01F03A20(im, "$p", func_free_01F0D9C8(32));
            return 3;
        } else {
            func_free_01F03A20(im, "$p", func_free_01F0D9C8(map));
            return 3;
        }
    case 18:
    case 25:
    case 27:
    case 39:
        return 4;
    case 14:
    case 15:
        if (!func_free_01F42CC0(map, me)) {
            func_free_01F03A20(im, "$p", func_free_01F0D9C8(32));
            return 3;
        } else {
            func_free_01F03A20(im, "$p", func_free_01F0D9C8(map));
            return 3;
        }
    default:
        func_free_01F03A20(im, "$p", func_free_01F0D9C8(map));
        return 3;
    }
}

void func_free_01F0DE68(Im *im)
{
    int act = im->act;
    int cid;

    func_free_01F052E8(act, 0x3B0);
    func_free_01F02C38(im, 17, 1, 17, act);
    func_free_01F02C38(im, act, 2, act, 17);
    cid = func_free_01F0DC28(act);
    func_free_01F03A20(im, "$o", func_free_01F0D860(cid));
    func_free_01F02C38(im, 17, func_free_01F0DD48(im, cid, act), 17, act);
    func_free_01F052E8(act, 0x20003B0);
}

void func_free_01F0DF38(Im *im)
{
    if (im->kind)
        func_free_01F0DE68(im);
}
