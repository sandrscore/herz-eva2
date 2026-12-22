/* Structures of the battle mode. Fields are named by offset until their use is known. */
#ifndef BATTLE_TYPES_H
#define BATTLE_TYPES_H

/* Character ids. */
typedef enum BtPid { PID_NONE, PID_BEGIN, PID_MAX = 17 } BtPid;
/* A cell of the building map. */
typedef struct BtCell { short x0, x2; } BtCell;
typedef struct BtPresent { unsigned short x0; short x2; } BtPresent;
typedef struct BtMemDat { int x0, x4, x8; unsigned short xC; unsigned char xE; int x10, x14; } BtMemDat;
typedef enum TabSt { TAB_IDLE, TAB_MOVE, TAB_TURN } TabSt;
extern char D_battle_01F6E2E8[];
extern char D_battle_01F6E2F0[];
extern char D_battle_01F6E2F8[];
extern char D_battle_01F6E300[];
extern char D_battle_01F6E308[];
extern char D_battle_01F6E310[];

typedef struct Bt104Info Bt104Info;
typedef struct Bt128Info Bt128Info;
typedef struct Bt37Info Bt37Info;
typedef struct Bt37Info2 Bt37Info2;
typedef struct Bt69Info Bt69Info;
typedef struct Bt76Info Bt76Info;
typedef struct Bt76Info2 Bt76Info2;
typedef struct BtAngel BtAngel;
typedef struct BtAngel2Info BtAngel2Info;
typedef struct BtAngelInfo BtAngelInfo;
typedef struct BtAngelInfo2 BtAngelInfo2;
typedef struct BtAngelevInfo BtAngelevInfo;
typedef struct BtAngelevInfo10 BtAngelevInfo10;
typedef struct BtAngelevInfo11 BtAngelevInfo11;
typedef struct BtAngelevInfo12 BtAngelevInfo12;
typedef struct BtAngelevInfo13 BtAngelevInfo13;
typedef struct BtAngelevInfo14 BtAngelevInfo14;
typedef struct BtAngelevInfo15 BtAngelevInfo15;
typedef struct BtAngelevInfo2 BtAngelevInfo2;
typedef struct BtAngelevInfo3 BtAngelevInfo3;
typedef struct BtAngelevInfo4 BtAngelevInfo4;
typedef struct BtAngelevInfo5 BtAngelevInfo5;
typedef struct BtAngelevInfo6 BtAngelevInfo6;
typedef struct BtAngelevInfo7 BtAngelevInfo7;
typedef struct BtAngelevInfo8 BtAngelevInfo8;
typedef struct BtAngelevInfo9 BtAngelevInfo9;
typedef struct BtArgInfo BtArgInfo;
typedef struct BtAttackInfo BtAttackInfo;
typedef struct BtAuto BtAuto;
typedef struct BtAuto1Info BtAuto1Info;
typedef struct BtAuto1Info2 BtAuto1Info2;
typedef struct BtAuto1Info3 BtAuto1Info3;
typedef struct BtAuto1Info4 BtAuto1Info4;
typedef struct BtAuto1Info5 BtAuto1Info5;
typedef struct BtAuto1Info6 BtAuto1Info6;
typedef struct BtAuto1Info7 BtAuto1Info7;
typedef struct BtBattery BtBattery;
typedef struct BtBtim BtBtim;
typedef struct BtBtlmapInfo BtBtlmapInfo;
typedef struct BtBtlmapInfo2 BtBtlmapInfo2;
typedef struct BtBuild BtBuild;
typedef struct BtBuildInfo BtBuildInfo;
typedef struct BtBuildInfo2 BtBuildInfo2;
typedef struct BtBuildInfo3 BtBuildInfo3;
typedef struct BtBuildInfo4 BtBuildInfo4;
typedef struct BtBuildInfo5 BtBuildInfo5;
typedef struct BtBuildInfo6 BtBuildInfo6;
typedef struct BtBuildInfo7 BtBuildInfo7;
typedef struct BtBuildInfo8 BtBuildInfo8;
typedef struct BtC2workInfo BtC2workInfo;
typedef struct BtC2workInfo2 BtC2workInfo2;
typedef struct BtCable BtCable;
typedef struct BtCableInfo2 BtCableInfo2;
typedef struct BtCableInfo3 BtCableInfo3;
typedef struct BtCableInfo4 BtCableInfo4;
typedef struct BtCableInfo7 BtCableInfo7;
typedef struct BtCell BtCell;
typedef struct BtCharaInfo BtCharaInfo;
typedef struct BtChrselInfo BtChrselInfo;
typedef struct BtChrselInfo2 BtChrselInfo2;
typedef struct BtCity BtCity;
typedef struct BtCityInfo BtCityInfo;
typedef struct BtCityInfo2 BtCityInfo2;
typedef struct BtCityInfo3 BtCityInfo3;
typedef struct BtCityInfo4 BtCityInfo4;
typedef struct BtCityInfo5 BtCityInfo5;
typedef struct BtCmap BtCmap;
typedef struct BtCmapInfo BtCmapInfo;
typedef struct BtCmapInfo2 BtCmapInfo2;
typedef struct BtCmapInfo3 BtCmapInfo3;
typedef struct BtCounterInfo BtCounterInfo;
typedef struct BtCounterInfo10 BtCounterInfo10;
typedef struct BtCounterInfo12 BtCounterInfo12;
typedef struct BtCounterInfo13 BtCounterInfo13;
typedef struct BtCounterInfo2 BtCounterInfo2;
typedef struct BtCounterInfo3 BtCounterInfo3;
typedef struct BtCounterInfo4 BtCounterInfo4;
typedef struct BtCounterInfo5 BtCounterInfo5;
typedef struct BtCounterInfo6 BtCounterInfo6;
typedef struct BtCounterInfo7 BtCounterInfo7;
typedef struct BtCounterInfo8 BtCounterInfo8;
typedef struct BtCounterInfo9 BtCounterInfo9;
typedef struct BtCrossInfo BtCrossInfo;
typedef struct BtDamageInfo BtDamageInfo;
typedef struct BtDataInfo BtDataInfo;
typedef struct BtDataInfo2 BtDataInfo2;
typedef struct BtDebugInfo BtDebugInfo;
typedef struct BtDebugInfo2 BtDebugInfo2;
typedef struct BtDebugInfo3 BtDebugInfo3;
typedef struct BtDebugInfo4 BtDebugInfo4;
typedef struct BtDebugInfo5 BtDebugInfo5;
typedef struct BtDefobjInfo BtDefobjInfo;
typedef struct BtDefobjInfo2 BtDefobjInfo2;
typedef struct BtDefobjInfo3 BtDefobjInfo3;
typedef struct BtDefobjInfo4 BtDefobjInfo4;
typedef struct BtDefobjInfo5 BtDefobjInfo5;
typedef struct BtDemoInfo BtDemoInfo;
typedef struct BtDemoInfo2 BtDemoInfo2;
typedef struct BtDemoInfo3 BtDemoInfo3;
typedef struct BtDemoInfo4 BtDemoInfo4;
typedef struct BtDemoInfo8 BtDemoInfo8;
typedef struct BtDemoInfo9 BtDemoInfo9;
typedef struct BtDemocInfo BtDemocInfo;
typedef struct BtDemoscInfo BtDemoscInfo;
typedef struct BtDemoskInfo BtDemoskInfo;
typedef struct BtDemoskInfo2 BtDemoskInfo2;
typedef struct BtDemotInfo BtDemotInfo;
typedef struct BtDemotInfo2 BtDemotInfo2;
typedef struct BtDemotInfo3 BtDemotInfo3;
typedef struct BtDemotInfo4 BtDemotInfo4;
typedef struct BtDemotInfo5 BtDemotInfo5;
typedef struct BtDemotInfo6 BtDemotInfo6;
typedef struct BtDemotInfo7 BtDemotInfo7;
typedef struct BtDemotInfo8 BtDemotInfo8;
typedef struct BtDomeInfo BtDomeInfo;
typedef struct BtEff BtEff;
typedef struct BtEnemyInfo BtEnemyInfo;
typedef struct BtEnemyInfo2 BtEnemyInfo2;
typedef struct BtEnemyInfo3 BtEnemyInfo3;
typedef struct BtEnemyInfo4 BtEnemyInfo4;
typedef struct BtEnv BtEnv;
typedef struct BtEnv11Info BtEnv11Info;
typedef struct BtEnv2Info BtEnv2Info;
typedef struct BtEnv3Info BtEnv3Info;
typedef struct BtEnv9Info BtEnv9Info;
typedef struct BtEnv9Info2 BtEnv9Info2;
typedef struct BtEquipInfo BtEquipInfo;
typedef struct BtEva2Info BtEva2Info;
typedef struct BtEva2Info2 BtEva2Info2;
typedef struct BtEva2Info3 BtEva2Info3;
typedef struct BtEva2Info4 BtEva2Info4;
typedef struct BtEva2Info5 BtEva2Info5;
typedef struct BtEva2Info6 BtEva2Info6;
typedef struct BtEva2Info7 BtEva2Info7;
typedef struct BtEva2Info8 BtEva2Info8;
typedef struct BtEvaInfo BtEvaInfo;
typedef struct BtEvaInfo2 BtEvaInfo2;
typedef struct BtEvaInfo3 BtEvaInfo3;
typedef struct BtEvaInfo4 BtEvaInfo4;
typedef struct BtEvent1Info BtEvent1Info;
typedef struct BtEvent1Info2 BtEvent1Info2;
typedef struct BtEvent1Info3 BtEvent1Info3;
typedef struct BtEvent1Info4 BtEvent1Info4;
typedef struct BtEvent2Info BtEvent2Info;
typedef struct BtEvent2Info10 BtEvent2Info10;
typedef struct BtEvent2Info11 BtEvent2Info11;
typedef struct BtEvent2Info12 BtEvent2Info12;
typedef struct BtEvent2Info13 BtEvent2Info13;
typedef struct BtEvent2Info14 BtEvent2Info14;
typedef struct BtEvent2Info15 BtEvent2Info15;
typedef struct BtEvent2Info16 BtEvent2Info16;
typedef struct BtEvent2Info17 BtEvent2Info17;
typedef struct BtEvent2Info18 BtEvent2Info18;
typedef struct BtEvent2Info19 BtEvent2Info19;
typedef struct BtEvent2Info2 BtEvent2Info2;
typedef struct BtEvent2Info20 BtEvent2Info20;
typedef struct BtEvent2Info21 BtEvent2Info21;
typedef struct BtEvent2Info22 BtEvent2Info22;
typedef struct BtEvent2Info23 BtEvent2Info23;
typedef struct BtEvent2Info24 BtEvent2Info24;
typedef struct BtEvent2Info25 BtEvent2Info25;
typedef struct BtEvent2Info26 BtEvent2Info26;
typedef struct BtEvent2Info27 BtEvent2Info27;
typedef struct BtEvent2Info28 BtEvent2Info28;
typedef struct BtEvent2Info29 BtEvent2Info29;
typedef struct BtEvent2Info30 BtEvent2Info30;
typedef struct BtEvent2Info32 BtEvent2Info32;
typedef struct BtEvent2Info4 BtEvent2Info4;
typedef struct BtEvent2Info5 BtEvent2Info5;
typedef struct BtEvent2Info6 BtEvent2Info6;
typedef struct BtEvent2Info7 BtEvent2Info7;
typedef struct BtEvent2Info8 BtEvent2Info8;
typedef struct BtEvent2Info9 BtEvent2Info9;
typedef struct BtEvfunc BtEvfunc;
typedef struct BtEvfuncInfo BtEvfuncInfo;
typedef struct BtEvfuncInfo10 BtEvfuncInfo10;
typedef struct BtEvfuncInfo11 BtEvfuncInfo11;
typedef struct BtEvfuncInfo12 BtEvfuncInfo12;
typedef struct BtEvfuncInfo13 BtEvfuncInfo13;
typedef struct BtEvfuncInfo14 BtEvfuncInfo14;
typedef struct BtEvfuncInfo15 BtEvfuncInfo15;
typedef struct BtEvfuncInfo16 BtEvfuncInfo16;
typedef struct BtEvfuncInfo17 BtEvfuncInfo17;
typedef struct BtEvfuncInfo18 BtEvfuncInfo18;
typedef struct BtEvfuncInfo2 BtEvfuncInfo2;
typedef struct BtEvfuncInfo20 BtEvfuncInfo20;
typedef struct BtEvfuncInfo21 BtEvfuncInfo21;
typedef struct BtEvfuncInfo22 BtEvfuncInfo22;
typedef struct BtEvfuncInfo23 BtEvfuncInfo23;
typedef struct BtEvfuncInfo24 BtEvfuncInfo24;
typedef struct BtEvfuncInfo25 BtEvfuncInfo25;
typedef struct BtEvfuncInfo26 BtEvfuncInfo26;
typedef struct BtEvfuncInfo27 BtEvfuncInfo27;
typedef struct BtEvfuncInfo28 BtEvfuncInfo28;
typedef struct BtEvfuncInfo29 BtEvfuncInfo29;
typedef struct BtEvfuncInfo3 BtEvfuncInfo3;
typedef struct BtEvfuncInfo30 BtEvfuncInfo30;
typedef struct BtEvfuncInfo31 BtEvfuncInfo31;
typedef struct BtEvfuncInfo32 BtEvfuncInfo32;
typedef struct BtEvfuncInfo33 BtEvfuncInfo33;
typedef struct BtEvfuncInfo34 BtEvfuncInfo34;
typedef struct BtEvfuncInfo35 BtEvfuncInfo35;
typedef struct BtEvfuncInfo36 BtEvfuncInfo36;
typedef struct BtEvfuncInfo4 BtEvfuncInfo4;
typedef struct BtEvfuncInfo5 BtEvfuncInfo5;
typedef struct BtEvfuncInfo6 BtEvfuncInfo6;
typedef struct BtEvfuncInfo7 BtEvfuncInfo7;
typedef struct BtEvfuncInfo8 BtEvfuncInfo8;
typedef struct BtEvfuncInfo9 BtEvfuncInfo9;
typedef struct BtFlagInfo BtFlagInfo;
typedef struct BtFlagInfo2 BtFlagInfo2;
typedef struct BtFlowInfo BtFlowInfo;
typedef struct BtGaugeInfo BtGaugeInfo;
typedef struct BtGaugeInfo2 BtGaugeInfo2;
typedef struct BtGaugeInfo3 BtGaugeInfo3;
typedef struct BtGaugeInfo4 BtGaugeInfo4;
typedef struct BtGaugeInfo5 BtGaugeInfo5;
typedef struct BtGaugeInfo6 BtGaugeInfo6;
typedef struct BtGaugeInfo7 BtGaugeInfo7;
typedef struct BtGeofroInfo BtGeofroInfo;
typedef struct BtGuideInfo BtGuideInfo;
typedef struct BtGuideInfo2 BtGuideInfo2;
typedef struct BtIm319Info BtIm319Info;
typedef struct BtIm319Info2 BtIm319Info2;
typedef struct BtIm319Info3 BtIm319Info3;
typedef struct BtIm660 BtIm660;
typedef struct BtIm660Info BtIm660Info;
typedef struct BtIm660Info2 BtIm660Info2;
typedef struct BtIm660Info3 BtIm660Info3;
typedef struct BtIm660Info4 BtIm660Info4;
typedef struct BtIm660Info5 BtIm660Info5;
typedef struct BtImInfo BtImInfo;
typedef struct BtImInfo10 BtImInfo10;
typedef struct BtImInfo11 BtImInfo11;
typedef struct BtImInfo2 BtImInfo2;
typedef struct BtImInfo3 BtImInfo3;
typedef struct BtImInfo4 BtImInfo4;
typedef struct BtImInfo5 BtImInfo5;
typedef struct BtImInfo6 BtImInfo6;
typedef struct BtImInfo7 BtImInfo7;
typedef struct BtImInfo8 BtImInfo8;
typedef struct BtImInfo9 BtImInfo9;
typedef struct BtImtextInfo BtImtextInfo;
typedef struct BtImtextInfo2 BtImtextInfo2;
typedef struct BtImtextInfo3 BtImtextInfo3;
typedef struct BtInfoInfo BtInfoInfo;
typedef struct BtInfoInfo10 BtInfoInfo10;
typedef struct BtInfoInfo11 BtInfoInfo11;
typedef struct BtInfoInfo12 BtInfoInfo12;
typedef struct BtInfoInfo13 BtInfoInfo13;
typedef struct BtInfoInfo2 BtInfoInfo2;
typedef struct BtInfoInfo4 BtInfoInfo4;
typedef struct BtInfoInfo5 BtInfoInfo5;
typedef struct BtInfoInfo6 BtInfoInfo6;
typedef struct BtInfoInfo7 BtInfoInfo7;
typedef struct BtInfoInfo8 BtInfoInfo8;
typedef struct BtIsrafeInfo BtIsrafeInfo;
typedef struct BtKaworu BtKaworu;
typedef struct BtKaworuInfo BtKaworuInfo;
typedef struct BtKiraInfo2 BtKiraInfo2;
typedef struct BtKiraInfo3 BtKiraInfo3;
typedef struct BtKiraInfo4 BtKiraInfo4;
typedef struct BtKiraInfo5 BtKiraInfo5;
typedef struct BtKiraInfo6 BtKiraInfo6;
typedef struct BtKiraInfo7 BtKiraInfo7;
typedef struct BtKiraInfo8 BtKiraInfo8;
typedef struct BtLaughInfo BtLaughInfo;
typedef struct BtLaughInfo2 BtLaughInfo2;
typedef struct BtMainInfo BtMainInfo;
typedef struct BtMapInfo BtMapInfo;
typedef struct BtMapInfo10 BtMapInfo10;
typedef struct BtMapInfo11 BtMapInfo11;
typedef struct BtMapInfo12 BtMapInfo12;
typedef struct BtMapInfo13 BtMapInfo13;
typedef struct BtMapInfo14 BtMapInfo14;
typedef struct BtMapInfo15 BtMapInfo15;
typedef struct BtMapInfo16 BtMapInfo16;
typedef struct BtMapInfo17 BtMapInfo17;
typedef struct BtMapInfo18 BtMapInfo18;
typedef struct BtMapInfo19 BtMapInfo19;
typedef struct BtMapInfo2 BtMapInfo2;
typedef struct BtMapInfo20 BtMapInfo20;
typedef struct BtMapInfo3 BtMapInfo3;
typedef struct BtMapInfo4 BtMapInfo4;
typedef struct BtMapInfo5 BtMapInfo5;
typedef struct BtMapInfo6 BtMapInfo6;
typedef struct BtMapInfo7 BtMapInfo7;
typedef struct BtMapInfo8 BtMapInfo8;
typedef struct BtMapInfo9 BtMapInfo9;
typedef struct BtMapView BtMapView;
typedef struct BtMemDat BtMemDat;
typedef struct BtMemoryInfo BtMemoryInfo;
typedef struct BtMemoryInfo2 BtMemoryInfo2;
typedef struct BtMemoryInfo3 BtMemoryInfo3;
typedef struct BtMemoryInfo4 BtMemoryInfo4;
typedef struct BtMenu BtMenu;
typedef struct BtMiscInfo BtMiscInfo;
typedef struct BtMiscInfo2 BtMiscInfo2;
typedef struct BtMiscInfo3 BtMiscInfo3;
typedef struct BtMiscInfo4 BtMiscInfo4;
typedef struct BtMiscInfo5 BtMiscInfo5;
typedef struct BtMissi4Info BtMissi4Info;
typedef struct BtMissi4Info2 BtMissi4Info2;
typedef struct BtMissi4Info3 BtMissi4Info3;
typedef struct BtMmdlInfo BtMmdlInfo;
typedef struct BtMmdlInfo2 BtMmdlInfo2;
typedef struct BtMmdlInfo3 BtMmdlInfo3;
typedef struct BtMmdlInfo4 BtMmdlInfo4;
typedef struct BtNpc BtNpc;
typedef struct BtNpcevaInfo BtNpcevaInfo;
typedef struct BtNpcevaInfo2 BtNpcevaInfo2;
typedef struct BtNpcevaInfo3 BtNpcevaInfo3;
typedef struct BtNpcevaInfo6 BtNpcevaInfo6;
typedef struct BtNpcevaInfo7 BtNpcevaInfo7;
typedef struct BtNpcevaInfo8 BtNpcevaInfo8;
typedef struct BtOpera BtOpera;
typedef struct BtOpera1Info BtOpera1Info;
typedef struct BtOpera1Info10 BtOpera1Info10;
typedef struct BtOpera1Info11 BtOpera1Info11;
typedef struct BtOpera1Info12 BtOpera1Info12;
typedef struct BtOpera1Info2 BtOpera1Info2;
typedef struct BtOpera1Info3 BtOpera1Info3;
typedef struct BtOpera1Info4 BtOpera1Info4;
typedef struct BtOpera1Info5 BtOpera1Info5;
typedef struct BtOpera1Info6 BtOpera1Info6;
typedef struct BtOpera1Info7 BtOpera1Info7;
typedef struct BtOpera1Info8 BtOpera1Info8;
typedef struct BtOpera1Info9 BtOpera1Info9;
typedef struct BtPcmis BtPcmis;
typedef struct BtPcmisInfo BtPcmisInfo;
typedef struct BtPcmisInfo2 BtPcmisInfo2;
typedef struct BtPcmisInfo3 BtPcmisInfo3;
typedef struct BtPcmisInfo4 BtPcmisInfo4;
typedef struct BtPcmisInfo5 BtPcmisInfo5;
typedef struct BtPcmisInfo6 BtPcmisInfo6;
typedef struct BtPcmisInfo7 BtPcmisInfo7;
typedef struct BtPcmisInfo8 BtPcmisInfo8;
typedef struct BtPos BtPos;
typedef struct BtPoslistInfo BtPoslistInfo;
typedef struct BtPoslistInfo2 BtPoslistInfo2;
typedef struct BtPrimInfo BtPrimInfo;
typedef struct BtPrimInfo2 BtPrimInfo2;
typedef struct BtRefInfo BtRefInfo;
typedef struct BtRefInfo10 BtRefInfo10;
typedef struct BtRefInfo11 BtRefInfo11;
typedef struct BtRefInfo12 BtRefInfo12;
typedef struct BtRefInfo13 BtRefInfo13;
typedef struct BtRefInfo14 BtRefInfo14;
typedef struct BtRefInfo18 BtRefInfo18;
typedef struct BtRefInfo19 BtRefInfo19;
typedef struct BtRefInfo2 BtRefInfo2;
typedef struct BtRefInfo22 BtRefInfo22;
typedef struct BtRefInfo23 BtRefInfo23;
typedef struct BtRefInfo24 BtRefInfo24;
typedef struct BtRefInfo26 BtRefInfo26;
typedef struct BtRefInfo3 BtRefInfo3;
typedef struct BtRefInfo30 BtRefInfo30;
typedef struct BtRefInfo31 BtRefInfo31;
typedef struct BtRefInfo32 BtRefInfo32;
typedef struct BtRefInfo34 BtRefInfo34;
typedef struct BtRefInfo36 BtRefInfo36;
typedef struct BtRefInfo37 BtRefInfo37;
typedef struct BtRefInfo38 BtRefInfo38;
typedef struct BtRefInfo39 BtRefInfo39;
typedef struct BtRefInfo41 BtRefInfo41;
typedef struct BtRefInfo42 BtRefInfo42;
typedef struct BtRefInfo43 BtRefInfo43;
typedef struct BtRefInfo47 BtRefInfo47;
typedef struct BtRefInfo5 BtRefInfo5;
typedef struct BtRefInfo50 BtRefInfo50;
typedef struct BtRefInfo52 BtRefInfo52;
typedef struct BtRefInfo53 BtRefInfo53;
typedef struct BtRefInfo54 BtRefInfo54;
typedef struct BtRefInfo55 BtRefInfo55;
typedef struct BtRefInfo57 BtRefInfo57;
typedef struct BtRefInfo65 BtRefInfo65;
typedef struct BtRefInfo66 BtRefInfo66;
typedef struct BtRefInfo68 BtRefInfo68;
typedef struct BtRefInfo69 BtRefInfo69;
typedef struct BtRefInfo7 BtRefInfo7;
typedef struct BtRefInfo9 BtRefInfo9;
typedef struct BtReport BtReport;
typedef struct BtReportInfo BtReportInfo;
typedef struct BtReportInfo2 BtReportInfo2;
typedef struct BtReportInfo3 BtReportInfo3;
typedef struct BtReportInfo4 BtReportInfo4;
typedef struct BtResWork BtResWork;
typedef struct BtResultInfo BtResultInfo;
typedef struct BtResultInfo2 BtResultInfo2;
typedef struct BtResultInfo3 BtResultInfo3;
typedef struct BtResultInfo4 BtResultInfo4;
typedef struct BtRing BtRing;
typedef struct BtRingInfo BtRingInfo;
typedef struct BtSel BtSel;
typedef struct BtSightInfo BtSightInfo;
typedef struct BtSimulaInfo BtSimulaInfo;
typedef struct BtSimulaInfo2 BtSimulaInfo2;
typedef struct BtSmap BtSmap;
typedef struct BtSmapInfo BtSmapInfo;
typedef struct BtSmapInfo2 BtSmapInfo2;
typedef struct BtSmapInfo3 BtSmapInfo3;
typedef struct BtSnapInfo BtSnapInfo;
typedef struct BtSnapInfo2 BtSnapInfo2;
typedef struct BtStat BtStat;
typedef struct BtStatInfo BtStatInfo;
typedef struct BtStatInfo2 BtStatInfo2;
typedef struct BtStatInfo3 BtStatInfo3;
typedef struct BtStatInfo4 BtStatInfo4;
typedef struct BtStatInfo5 BtStatInfo5;
typedef struct BtStatInfo6 BtStatInfo6;
typedef struct BtStatInfo7 BtStatInfo7;
typedef struct BtStatInfo8 BtStatInfo8;
typedef struct BtStatInfo9 BtStatInfo9;
typedef struct BtStudyInfo BtStudyInfo;
typedef struct BtStudyInfo10 BtStudyInfo10;
typedef struct BtStudyInfo2 BtStudyInfo2;
typedef struct BtStudyInfo3 BtStudyInfo3;
typedef struct BtStudyInfo4 BtStudyInfo4;
typedef struct BtStudyInfo5 BtStudyInfo5;
typedef struct BtStudyInfo6 BtStudyInfo6;
typedef struct BtStudyInfo7 BtStudyInfo7;
typedef struct BtStudyInfo8 BtStudyInfo8;
typedef struct BtStudyInfo9 BtStudyInfo9;
typedef struct BtSubtexInfo BtSubtexInfo;
typedef struct BtTabenvInfo BtTabenvInfo;
typedef struct BtTabenvInfo2 BtTabenvInfo2;
typedef struct BtTabenvInfo3 BtTabenvInfo3;
typedef struct BtTabenvInfo4 BtTabenvInfo4;
typedef struct BtTabenvInfo5 BtTabenvInfo5;
typedef struct BtTabrisInfo BtTabrisInfo;
typedef struct BtUlist BtUlist;
typedef struct BtUlistInfo BtUlistInfo;
typedef struct BtUlistInfo2 BtUlistInfo2;
typedef struct BtUlistInfo3 BtUlistInfo3;
typedef struct BtUlogInfo BtUlogInfo;
typedef struct BtUnit BtUnit;
typedef struct BtUnitData BtUnitData;
typedef struct BtUnitInfo BtUnitInfo;
typedef struct BtUnitInfo2 BtUnitInfo2;
typedef struct BtUnitInfo3 BtUnitInfo3;
typedef struct BtUnitInfo4 BtUnitInfo4;
typedef struct BtUnitWork BtUnitWork;
typedef struct BtUnitstInfo BtUnitstInfo;
typedef struct BtUnitstInfo2 BtUnitstInfo2;
typedef struct BtUnitstInfo3 BtUnitstInfo3;
typedef struct BtUnitwkInfo BtUnitwkInfo;
typedef struct BtUobj BtUobj;
typedef struct BtUobjInfo BtUobjInfo;
typedef struct BtUobjInfo2 BtUobjInfo2;
typedef struct BtUobjInfo3 BtUobjInfo3;
typedef struct BtVirtuaInfo BtVirtuaInfo;
typedef struct BtVirtuaInfo2 BtVirtuaInfo2;
typedef struct BtVirtuaInfo4 BtVirtuaInfo4;
typedef struct BtVunitInfo BtVunitInfo;
typedef struct BtVunitInfo2 BtVunitInfo2;
typedef struct BtVunitInfo3 BtVunitInfo3;
typedef struct BtWork BtWork;
typedef struct BtlMap BtlMap;
typedef struct Chara Chara;
typedef struct EvCamera EvCamera;
typedef struct EvEnd EvEnd;
typedef struct EvaSlots EvaSlots;
typedef struct Event Event;
typedef struct GmDate GmDate;
typedef struct GmEventArg GmEventArg;
typedef struct GmMenuItem GmMenuItem;
typedef struct HHCamera HHCamera;
typedef struct HHFontSet HHFontSet;
typedef struct HHLight HHLight;
typedef struct HHMaterial HHMaterial;
typedef struct HHModel HHModel;
typedef struct HHScene HHScene;
typedef struct HHTask HHTask;
typedef struct HHTex HHTex;
typedef struct HHTextFont HHTextFont;
typedef struct Im Im;
typedef struct MemStat MemStat;
typedef struct UnitData UnitData;

/* A position or direction in metres. */
struct BtPos {
    float x, y, z, w;
};

struct BtAngel {
    BtPos *x0;
    char pad4[0x9C];
    int xA0;  /* +0xA0 */
    char padA4[0x4];
    int xA8;  /* +0xA8 */
    int xAC;  /* +0xAC */
    char padB0[0x8];
    float xB8;  /* +0xB8 */
    float xBC;  /* +0xBC */
    int xC0;  /* +0xC0 */
    int xC4;  /* +0xC4 */
    int xC8;  /* +0xC8 */
};

struct BtAuto {
    int x0;
    char pad4[0x8];
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    char pad14[0x8];
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    short x24;  /* +0x24 */
    short x26;  /* +0x26 */
    BtWork *x28;  /* +0x28 */
};

struct BtBattery {    /* 0x30 */
    HHObject *x0;
    HHObject *x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    short x18;  /* +0x18 */
    short x1A;  /* +0x1A */
    char pad1C[0x4];
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
    char pad28[0x8];
};

struct BtBtim {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10[3];  /* +0x10 */
    int x1C[3];  /* +0x1C */
    int x28;  /* +0x28 */
};

struct BtBuild {
    char x0;
    char pad1[0x3];
    short x4;  /* +0x4 */
    short x6;  /* +0x6 */
    BtUnit *x8;  /* +0x8 */
    int xC;  /* +0xC */
    float x10;  /* +0x10 */
    BtUnit *x14;  /* +0x14 */
    char pad18[0x4];
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    BtMapInfo *x24;  /* +0x24 */
    int x28;  /* +0x28 */
    BtUnit **x2C;  /* +0x2C */
    BtUnit *x30[64];  /* +0x30 */
};

struct BtCableInfo2 {
    float x0;
    char pad4[0x4];
    float x8;
    char padC[0x4];
    float x10;
    char pad14[0x4];
    float x18;
};

struct BtCable {
    char x0;
    char pad1[0x1];
    unsigned short x2;  /* +0x2 */
    HHObject *x4;  /* +0x4 */
    BtUnit *x8;  /* +0x8 */
    float xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    BtPos x20[53];  /* +0x20 */
    int x370;  /* +0x370 */
    char pad374[0xD0];
    BtRefInfo57 *x444;  /* +0x444 */
    char pad448[0x4];
    int x44C;  /* +0x44C */
    int x450;  /* +0x450 */
    int x454;  /* +0x454 */
    BtCableInfo2 x458;  /* +0x458 */
    char pad474[0x684];
    short xAF8;  /* +0xAF8 */
    char padAFA[0x6A6];
    int x11A0;  /* +0x11A0 */
    char pad11A4[0x4];
    int x11A8;  /* +0x11A8 */
};

struct Bt104Info {
    float x0;
    char pad4[0x4];
    BtGaugeInfo2 *x8;
    char padC[0x8];
    int x14;
    BtGaugeInfo2 *x18;
};

struct BtCity {
    char x0;
    char pad1[0x3];
    BtlMap *x4;  /* +0x4 */
    BtDataInfo *x8;  /* +0x8 */
    short xC;  /* +0xC */
    short xE;  /* +0xE */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    BtRefInfo36 *x18;  /* +0x18 */
    char pad1C[0x4];
    int x20;  /* +0x20 */
};

struct BtCmap {
    int x0;
    int x4;
    int x8;
    char padC[0x8];
    BtEnv *x14;
    BtCmapInfo *x18;
};

struct BtEff {
    BtEff *x0;
    char x4;
    char x5;
    char pad6[0x2];
    int x8;
};

struct BtResWork {
    char x0;
    char pad1[0x3];
    int x4;  /* +0x4 */
    char pad8[0x20];
    int x28;  /* +0x28 */
    BtUnit *x2C;  /* +0x2C */
    int x30;  /* +0x30 */
    char pad34[0xAC];
    BtEnv *xE0;  /* +0xE0 */
    int xE4;  /* +0xE4 */
};

struct BtMapView {
    char x0;
    char x1;  /* +0x1 */
    char pad2[0x2];
    BtMapInfo18 *x4;  /* +0x4 */
    HHCamera *x8;  /* +0x8 */
    int xC;  /* +0xC */
    BtPos x10;  /* +0x10 */
    BtPos x20;  /* +0x20 */
    int x30;  /* +0x30 */
    int x34;  /* +0x34 */
    HHLight *x38;  /* +0x38 */
    BtDataInfo *x3C;  /* +0x3C */
    float x40;  /* +0x40 */
    float x44;  /* +0x44 */
};

struct BtEvfunc {
    int x0;
    int x4;  /* +0x4 */
    BtEnv *x8;  /* +0x8 */
    BtStat *xC;  /* +0xC */
    char pad10[0x8];
    int x18;  /* +0x18 */
    char pad1C[0x4];
    int x20;  /* +0x20 */
    BtMapInfo2 *x24;  /* +0x24 */
    int x28;  /* +0x28 */
    BtRefInfo22 *x2C;  /* +0x2C */
    BtCable *x30;  /* +0x30 */
};

struct BtSimulaInfo2 {
    int x0;
    BtEnv *x4;
};

struct BtEnv {    /* 0x288 */
    char x0;
    char x1;  /* +0x1 */
    char flag[8];  /* +0x2 */
    char padA[0x2];
    int xC;  /* +0xC */
    BtMapView x10;  /* +0x10 */
    BtEnv *x58;  /* +0x58 */
    char pad5C[0x4];
    BtCmap x60;  /* +0x60 */
    BtMmdlInfo *x7C;  /* +0x7C */
    BtUnit *x80;  /* +0x80 */
    BtUnit *x84;  /* +0x84 */
    BtEff *x88;  /* +0x88 */
    BtRing *x8C;  /* +0x8C */
    BtUobj *x90;  /* +0x90 */
    BtUobj *x94;  /* +0x94 */
    BtUnit *x98;  /* +0x98 */
    BtUnit *x9C;  /* +0x9C */
    BtUnit *xA0;  /* +0xA0 */
    BtUnit *xA4;  /* +0xA4 */
    BtUnit *xA8;  /* +0xA8 */
    BtUnit *xAC;  /* +0xAC */
    BtUnit *xB0;  /* +0xB0 */
    char padB4[0x8];
    int xBC;  /* +0xBC */
    BtUnit *xC0;  /* +0xC0 */
    char padC4[0xC];
    int xD0;  /* +0xD0 */
    char padD4[0x10];
    int xE4;  /* +0xE4 */
    int xE8;  /* +0xE8 */
    int xEC;  /* +0xEC */
    float xF0;  /* +0xF0 */
    int xF4;  /* +0xF4 */
    char padF8[0x18];
    float x110;  /* +0x110 */
    float x114;  /* +0x114 */
    BtBuild *x118;  /* +0x118 */
    BtResWork x11C;  /* +0x11C */
    BtPcmis *x204;  /* +0x204 */
    BtWork *x208;  /* +0x208 */
    BtReport *x20C;  /* +0x20C */
    BtBattery *x210;  /* +0x210 */
    BtSmap *x214;  /* +0x214 */
    int x218;  /* +0x218 */
    int x21C;  /* +0x21C */
    int x220;  /* +0x220 */
    BtSimulaInfo2 x224;  /* +0x224 */
    BtEvfunc x22C;  /* +0x22C */
    char pad260[0xC];
    int x26C;  /* +0x26C */
    int x270;  /* +0x270 */
    int x274;  /* +0x274 */
    BtEnemyInfo2 *x278;  /* +0x278 */
    BtUobj *x27C;  /* +0x27C */
    char pad280[0x4];
    int x284;  /* +0x284 */
};

struct BtImtextInfo2 {
    int x0;
    BtMapInfo *x4;
    int x8;
};

struct BtIm660 {
    int x0;
    int x4;  /* +0x4 */
    char pad8[0x2];
    short xA;  /* +0xA */
    short xC;  /* +0xC */
    BtPresent xE[4];  /* +0xE */
    short x1E;  /* +0x1E */
    BtWork *x20;  /* +0x20 */
    BtImtextInfo2 x24;  /* +0x24 */
    int x30;  /* +0x30 */
    int x34;  /* +0x34 */
    int x38;  /* +0x38 */
    int x3C;  /* +0x3C */
};

struct BtKaworu {    /* 0x20 */
    int x0;
    int x4;
    char x8;
    char pad9[0x3];
    int xC;
    int x10;
    int x14;
    char pad18[0x8];
};

struct BtNpc {
    BtUnit *x0;
    char pad4[0x34];
    BtEvaInfo *x38;  /* +0x38 */
    BtPos *x3C;  /* +0x3C */
    float x40;  /* +0x40 */
    int x44;  /* +0x44 */
    char pad48[0x4];
    int x4C;  /* +0x4C */
    float x50;  /* +0x50 */
    char pad54[0x4];
    float x58;  /* +0x58 */
    char pad5C[0x8];
    int x64;  /* +0x64 */
    int x68;  /* +0x68 */
    int x6C;  /* +0x6C */
    float x70;  /* +0x70 */
    int x74;  /* +0x74 */
    int x78;  /* +0x78 */
    int x7C;  /* +0x7C */
    int x80;  /* +0x80 */
    BtUnit *x84;  /* +0x84 */
    char pad88[0x8];
    BtPos x90;  /* +0x90 */
    BtUnit *xA0;  /* +0xA0 */
    char padA4[0xC];
    BtPos xB0;  /* +0xB0 */
    char padC0[0x4];
    BtUnit *xC4;  /* +0xC4 */
    int xC8;  /* +0xC8 */
    int xCC;  /* +0xCC */
    BtPos xD0;  /* +0xD0 */
    int xE0;  /* +0xE0 */
    BtCmapInfo3 *xE4;  /* +0xE4 */
    char padE8[0x8];
    BtPos xF0;  /* +0xF0 */
    int x100;  /* +0x100 */
};

struct BtSel {
    int x0;
    HHObject *x4;  /* +0x4 */
    HHObject *x8;  /* +0x8 */
    HHObject *xC;  /* +0xC */
    HHObject *x10;  /* +0x10 */
    HHObject *x14;  /* +0x14 */
    HHObject *x18;  /* +0x18 */
    HHObject *x1C;  /* +0x1C */
    HHObject *x20;  /* +0x20 */
    HHObject *x24;  /* +0x24 */
    HHObject *x28;  /* +0x28 */
    HHObject *x2C;  /* +0x2C */
    HHObject *x30;  /* +0x30 */
    HHObject *x34;  /* +0x34 */
    HHObject *x38;  /* +0x38 */
    HHObject *x3C;  /* +0x3C */
    HHObject *x40;  /* +0x40 */
    HHObject *x44;  /* +0x44 */
};

struct BtOpera1Info {
    HHObject *x0;
    HHObject *x4;
    HHObject *x8;
    HHObject *xC;
};

struct BtOpera {
    int x0;
    char pad4[0x14];
    char x18;  /* +0x18 */
    char pad19[0xB];
    BtOpera1Info x24;  /* +0x24 */
    char pad34[0x50];
    BtSel x84;  /* +0x84 */
    int xCC;  /* +0xCC */
    int xD0;  /* +0xD0 */
    int xD4;  /* +0xD4 */
    char padD8[0x8];
    int xE0;  /* +0xE0 */
};

struct BtUlistInfo {
    int x0;
    BtUnit *x4;  /* +0x4 */
    BtPos *x8;  /* +0x8 */
    BtPos xC;  /* +0xC */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    float x24;  /* +0x24 */
    char pad28[0x4];
    BtPos x2C;  /* +0x2C */
    float x3C;  /* +0x3C */
    float x40;  /* +0x40 */
    float x44;  /* +0x44 */
    unsigned char x48;  /* +0x48 */
    unsigned char x49;  /* +0x49 */
    char pad4A[0x2];
    int x4C;  /* +0x4C */
    int x50;  /* +0x50 */
    int x54;  /* +0x54 */
    float x58;  /* +0x58 */
    float x5C;  /* +0x5C */
    BtUnitData *x60;  /* +0x60 */
    char pad64[0x4];
    int x68;  /* +0x68 */
    int x6C;  /* +0x6C */
    int x70;  /* +0x70 */
    int x74;  /* +0x74 */
    BtPos *x78;  /* +0x78 */
    int x7C;  /* +0x7C */
    float x80;  /* +0x80 */
    float x84;  /* +0x84 */
    char pad88[0x4];
    int x8C;  /* +0x8C */
    BtUnit *x90;  /* +0x90 */
    int x94;  /* +0x94 */
    int x98;  /* +0x98 */
    int x9C;  /* +0x9C */
    int xA0;  /* +0xA0 */
    float xA4;  /* +0xA4 */
    int xA8;  /* +0xA8 */
};

struct BtPcmis {
    int x0;
    BtUnit *x4;
    BtUnit *x8;
    BtUlistInfo xC;
    int xB8;
    BtUnit *xBC[16];
};

struct BtReport {
    char x0;
    char pad1[0x3];
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
    char pad28[0x30];
    BtReportInfo4 *x58;  /* +0x58 */
    int x5C;  /* +0x5C */
    int x60;  /* +0x60 */
    int x64;  /* +0x64 */
    int x68;  /* +0x68 */
    int x6C;  /* +0x6C */
    int x70;  /* +0x70 */
    char pad74[0x4];
    int x78;  /* +0x78 */
    int x7C;  /* +0x7C */
    int x80;  /* +0x80 */
};

struct BtRing {
    BtRing *x0;
    BtUnit *x4;
    int x8;
    int xC;
    int x10;
    int x14;
};

struct BtSmap {
    char x0;
    char pad1[0x3];
    HHObject *x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    HHObject *x14;  /* +0x14 */
    int x18;  /* +0x18 */
    HHObject *x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    HHObject *x24;  /* +0x24 */
    char pad28[0x8];
    int x30;  /* +0x30 */
    HHObject *x34;  /* +0x34 */
    char pad38[0x1C];
    int x54;  /* +0x54 */
    int x58;  /* +0x58 */
    float x5C;  /* +0x5C */
    float x60;  /* +0x60 */
    int x64;  /* +0x64 */
    int x68;  /* +0x68 */
    int x6C;  /* +0x6C */
};

struct BtStat {
    char x0;
    char pad1[0x3];
    HHObject *x4;  /* +0x4 */
    HHObject *x8;  /* +0x8 */
    HHObject *xC;  /* +0xC */
    HHObject *x10;  /* +0x10 */
    HHObject *x14;  /* +0x14 */
    HHObject *x18;  /* +0x18 */
    HHObject *x1C;  /* +0x1C */
    HHObject *x20;  /* +0x20 */
    HHObject *x24;  /* +0x24 */
    HHObject *x28;  /* +0x28 */
    HHObject *x2C;  /* +0x2C */
    HHObject *x30;  /* +0x30 */
    HHObject *x34;  /* +0x34 */
    int x38;  /* +0x38 */
    int x3C;  /* +0x3C */
    int x40;  /* +0x40 */
    int x44;  /* +0x44 */
    int x48;  /* +0x48 */
    int x4C;  /* +0x4C */
    float x50;  /* +0x50 */
    int x54;  /* +0x54 */
    char pad58[0xC];
    int x64;  /* +0x64 */
    char pad68[0xC];
    int x74;  /* +0x74 */
    char pad78[0xC];
    int x84;  /* +0x84 */
    char pad88[0xC];
    short x94;  /* +0x94 */
    short x96;  /* +0x96 */
    short x98;  /* +0x98 */
    short x9A;  /* +0x9A */
    short x9C;  /* +0x9C */
    short x9E;  /* +0x9E */
    BtUnit *xA0;  /* +0xA0 */
    int xA4;  /* +0xA4 */
};

struct BtUlist {
    int x0;
    int x4[16];
    int x44[16];
    float x84[16];
    int xC4[16];
};

struct BtUnit {    /* 0xB0 */
    BtUnit *x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    BtPid xC;  /* +0xC */
    int x10;  /* +0x10 */
    char flag[8];  /* +0x14 */
    short x1C;  /* +0x1C */
    short x1E;  /* +0x1E */
    short x20;  /* +0x20 */
    short x22;  /* +0x22 */
    short x24;  /* +0x24 */
    unsigned short x26;  /* +0x26 */
    short x28;  /* +0x28 */
    short x2A;  /* +0x2A */
    short x2C;  /* +0x2C */
    char x2E;  /* +0x2E */
    char x2F;  /* +0x2F */
    int x30;  /* +0x30 */
    int x34;  /* +0x34 */
    int x38;  /* +0x38 */
    float x3C;  /* +0x3C */
    int x40;  /* +0x40 */
    float x44;  /* +0x44 */
    float x48;  /* +0x48 */
    int x4C;  /* +0x4C */
    float x50;  /* +0x50 */
    char pad54[0x4];
    float x58;  /* +0x58 */
    char pad5C[0x4];
    BtPos x60;  /* +0x60 */
    int x70;  /* +0x70 */
    BtUnitInfo2 *x74;  /* +0x74 */
    BtUnitInfo3 *x78;  /* +0x78 */
    BtUnit *x7C;  /* +0x7C */
    BtUobj *x80;  /* +0x80 */
    void (*x84)(BtUnit *, BtEnv *);
    int x88;  /* +0x88 */
    BtUnit *x8C;  /* +0x8C */
    short x90;  /* +0x90 */
    short x92;  /* +0x92 */
    short x94;  /* +0x94 */
    short x96;  /* +0x96 */
    BtUobj *x98;  /* +0x98 */
    BtCable *x9C;  /* +0x9C */
    BtSimulaInfo *xA0;  /* +0xA0 */
    BtCable *xA4;  /* +0xA4 */
    BtUnitWork *xA8;  /* +0xA8 */
    BtEnv *xAC;  /* +0xAC */
};

struct BtUnitData {
    int x0;
    int x4;
    int x8;
    float xC;
    BtPos *x10;
    int x14;
};

struct BtUnitWork {
    BtUnit *x0;
    BtRefInfo32 *x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    BtPos *x10;  /* +0x10 */
    char pad14[0x14];
    int x28;  /* +0x28 */
    char x2C;  /* +0x2C */
    char pad2D[0x3];
    int x30;  /* +0x30 */
    char pad34[0x4];
    BtUnit *x38;  /* +0x38 */
    BtPos *x3C;  /* +0x3C */
    BtPos x40;  /* +0x40 */
    int x50;  /* +0x50 */
    int x54;  /* +0x54 */
    float x58;  /* +0x58 */
    char pad5C[0x4];
    BtPos x60;  /* +0x60 */
    float x70;  /* +0x70 */
    float x74;  /* +0x74 */
    float x78;  /* +0x78 */
    unsigned char x7C;  /* +0x7C */
    unsigned char x7D;  /* +0x7D */
    char pad7E[0x2];
    int x80;  /* +0x80 */
    int x84;  /* +0x84 */
    int x88;  /* +0x88 */
    float x8C;  /* +0x8C */
    float x90;  /* +0x90 */
    BtUnitData *x94;  /* +0x94 */
    char pad98[0x4];
    int x9C;  /* +0x9C */
    int xA0;  /* +0xA0 */
    int xA4;  /* +0xA4 */
    int xA8;  /* +0xA8 */
    BtPos *xAC;  /* +0xAC */
    int xB0;  /* +0xB0 */
    float xB4;  /* +0xB4 */
    float xB8;  /* +0xB8 */
    char padBC[0x4];
    int xC0;  /* +0xC0 */
    BtUnit *xC4;  /* +0xC4 */
    int xC8;  /* +0xC8 */
    int xCC;  /* +0xCC */
    int xD0;  /* +0xD0 */
    int xD4;  /* +0xD4 */
    char padD8[0xC];
    int xE4;  /* +0xE4 */
    BtPcmis *xE8;  /* +0xE8 */
    BtWork *xEC;  /* +0xEC */
    int xF0;  /* +0xF0 */
    BtBattery *xF4;  /* +0xF4 */
    int xF8;  /* +0xF8 */
};

struct BtUobj {    /* 0x4C */
    int x0;
    BtPos *x4;  /* +0x4 */
    HHObject *x8;  /* +0x8 */
    HHObject *xC;  /* +0xC */
    HHObject *x10;  /* +0x10 */
    BtGaugeInfo3 *x14;  /* +0x14 */
    BtGaugeInfo3 *x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
    HHObject *x28;  /* +0x28 */
    unsigned char x2C;  /* +0x2C */
    char pad2D[0x3];
    int x30;  /* +0x30 */
    char pad34[0xC];
    int x40;  /* +0x40 */
    char pad44[0x8];
};

struct BtMiscInfo {
    short x0;
    short x2;
};

struct BtWork {
    char x0;
    char x1;  /* +0x1 */
    char x2;  /* +0x2 */
    char x3;  /* +0x3 */
    short x4;  /* +0x4 */
    short x6;  /* +0x6 */
    int x8[3];  /* +0x8 */
    int x14[3];  /* +0x14 */
    int x20[3];  /* +0x20 */
    BtCell x2C[3];  /* +0x2C */
    short x38;  /* +0x38 */
    char pad3A[0x6];
    int x40;  /* +0x40 */
    char pad44[0x20];
    short x64;  /* +0x64 */
    short x66;  /* +0x66 */
    char pad68[0x20];
    int x88;  /* +0x88 */
    BtMiscInfo x8C;  /* +0x8C */
    char pad90[0x1C];
    BtMiscInfo xAC;  /* +0xAC */
    char padB0[0x18];
    int xC8;  /* +0xC8 */
    int xCC;  /* +0xCC */
    char padD0[0x4];
    int xD4;  /* +0xD4 */
    int xD8;  /* +0xD8 */
    BtCity *xDC;  /* +0xDC */
    BtCity xE0;  /* +0xE0 */
    BtCity x104;  /* +0x104 */
    int x128;  /* +0x128 */
    int x12C;  /* +0x12C */
    char pad130[0x50];
};

struct BtlMap {
    short x0;
    short x2;
    int x4;
};

struct Chara {
    char pad0[0x23C];
    int x23C;
};

struct EvCamera {

};

struct EvEnd {

};

struct EvaSlots {

};

struct Event {
    int x0;
    int x4;
    int x8;
    int xC;
    int x10;
    int x14;
    int x18;
    int x1C;
    int x20;
    int x24;
    int x28;
    int x2C;
    int x30;
    int x34;
    int x38;
    int x3C;
    int x40;
    int x44;
    int x48;
    int x4C;
    BtEvfunc *x50;
    int x54;
    int x58;
    int x5C;
    int x60;
    int x64;
    int x68;
    int x6C;
    int x70;
    int x74;
    int x78;
    int x7C;
};

struct GmDate {

};

struct GmEventArg {

};

struct GmMenuItem {

};

struct HHCamera {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct HHFontSet {

};

struct HHLight {
    char pad0[0xE4];
    BtRefInfo54 *xE4;
};

struct HHMaterial {

};

struct HHModel {

};

struct HHScene {
    BtRefInfo43 *x0;
    int x4;
    int x8;
    int xC;
    int x10;
    int x14;
};

struct HHTask {

};

struct HHTex {

};

struct HHTextFont {

};

struct Im {

};

struct MemStat {

};

struct UnitData {
    int x0;
    float x4;  /* +0x4 */
    float x8;  /* +0x8 */
    int xC;  /* +0xC */
    float x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    short x1C;  /* +0x1C */
    short x1E;  /* +0x1E */
};

struct Bt128Info {
    Bt128Info *x0;
    BtPos *x4;
    BtPos *x8;
};

struct Bt37Info {
    char pad0[0x4];
    BtUnit *x4;
};

struct Bt37Info2 {    /* 0x110 */
    int x0;
    int x4;
    int x8;
    char padC[0x104];
};

struct Bt69Info {
    char pad0[0xA4];
    BtDefobjInfo3 *xA4;
};

struct Bt76Info {
    float x0;
    float x4;
    float x8;
    float xC;
    float x10;
    char pad14[0x4];
    float x18;
};

struct Bt76Info2 {
    float x0;
    float x4;
    float x8;
    float xC;
    float x10;
    char pad14[0x4];
    float x18;
};

struct BtAngel2Info {
    char pad0[0xA8];
    int xA8;
};

struct BtAngelInfo {
    char pad0[0xAC];
    BtEnv *xAC;
};

struct BtAngelInfo2 {
    char pad0[0xA8];
    int xA8;
};

struct BtAngelevInfo {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo10 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo11 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo12 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo13 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo14 {
    char pad0[0x24];
    int x24;
    int x28;
    int x2C;
    char pad30[0x4];
    int x34;
    int x38;
};

struct BtAngelevInfo15 {
    int x0;
};

struct BtAngelevInfo2 {    /* 0x2C */
    char pad0[0x4];
    int x4;
    char pad8[0x24];
};

struct BtAngelevInfo3 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo4 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo5 {
    char pad0[0x4];
    int x4;
    char pad8[0x8];
    int x10;
    char pad14[0x10];
    int x24;
    int x28;
};

struct BtAngelevInfo6 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo7 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo8 {
    char pad0[0x4];
    int x4;
};

struct BtAngelevInfo9 {
    char pad0[0x4];
    int x4;
};

struct BtArgInfo {
    int x0;
    int x4;
    int x8;
    int xC;
    int x10;
};

struct BtAttackInfo {
    int x0;
    short x4;
    short x6;
};

struct BtAuto1Info {
    char pad0[0x4];
    short x4;
};

struct BtAuto1Info2 {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    char pad20[0x4];
    short x24;  /* +0x24 */
    short x26;  /* +0x26 */
    BtWork *x28;  /* +0x28 */
};

struct BtAuto1Info3 {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    char padC[0x8];
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    char pad1C[0x4];
    int x20;  /* +0x20 */
    unsigned short x24;  /* +0x24 */
    unsigned short x26;  /* +0x26 */
    BtRefInfo5 *x28;  /* +0x28 */
};

struct BtAuto1Info4 {
    char pad0[0x4];
    short x4;
    char pad6[0x2];
    int x8[3];
    int x14[3];
};

struct BtAuto1Info5 {
    short x0;
    short x2;
    char pad4[0x4];
    int x8;
    char padC[0x20];
    BtMiscInfo x2C;
    char pad30[0x8];
    short x38;
    char pad3A[0x2A];
    BtMiscInfo x64;
};

struct BtAuto1Info6 {
    short x0;
    short x2;
};

struct BtAuto1Info7 {
    char pad0[0x4];
    short x4;
    char pad6[0x2];
    int x8;
    char padC[0x20];
    BtMiscInfo x2C;
    char pad30[0x8];
    short x38;
    char pad3A[0x2A];
    BtMiscInfo x64;
    char pad68[0x74];
    BtCity *xDC;
};

struct BtBtlmapInfo {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    char padC[0x4];
    int x10;  /* +0x10 */
    char pad14[0x4];
    int x18;  /* +0x18 */
    char pad1C[0x4];
    int x20;  /* +0x20 */
    char pad24[0x4];
    int x28;  /* +0x28 */
    char pad2C[0x4];
    int x30;  /* +0x30 */
    char pad34[0x4];
    BtlMap *x38;  /* +0x38 */
    int x3C;  /* +0x3C */
};

struct BtBtlmapInfo2 {
    char pad0[0x30];
    int x30;
    int x34;
    BtRefInfo47 *x38;
    int x3C;
};

struct BtBuildInfo {
    BtUnit *x0;
    short x4;
    short x6;
};

struct BtBuildInfo2 {
    char x0;
    char pad1[0x3];
    short x4;
    char pad6[0x2A];
    BtUnit *x30[64];
};

struct BtBuildInfo3 {
    char x0;
    char pad1[0x3];
    short x4;
    char pad6[0x2A];
    BtUnit *x30[64];
};

struct BtBuildInfo4 {
    unsigned char x0;
    char pad1[0x5F];
    float x60;
    char pad64[0x4];
    float x68;
};

struct BtBuildInfo5 {
    char pad0[0x4];
    short x4;
    short x6;
    BtBuildInfo4 *x8;
};

struct BtBuildInfo6 {
    char pad0[0x4];
    short x4;
    char pad6[0x22];
    int x28;
    BtUnit **x2C;
    BtUnit *x30[64];
};

struct BtBuildInfo7 {
    char pad0[0x4];
    short x4;
    short x6;
    char pad8[0x10];
    BtAngel *x18;
    char pad1C[0x14];
    BtUnit *x30[64];
};

struct BtBuildInfo8 {
    char pad0[0x4];
    short x4;
    short x6;
    char pad8[0x4];
    int xC;
    char pad10[0x10];
    int x20;
    int x24;
    char pad28[0x8];
    BtUnit *x30[64];
};

struct BtC2workInfo {
    short x0;
    short x2;
    char pad4[0x4];
    short x8;
    short xA;
    short xC;
    short xE;
};

struct BtC2workInfo2 {
    short x0;
    short x2;
};

struct BtCableInfo3 {
    short x0;
    short x2;
    float x4;
};

struct BtCableInfo4 {
    short x0;
    short x2;
    float x4;
    short x8;
    short xA;
    char padC[0x448];
    int x454;
};

struct BtCableInfo7 {
    BtPos x0;
};

struct BtCharaInfo {
    char pad0[0x4];
    int x4;
};

struct BtChrselInfo {
    BtRefInfo69 *x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
};

struct BtChrselInfo2 {
    int x0;
};

struct BtCityInfo {
    short x0;
    short x2;
    short x4;
    short x6;
};

struct BtCityInfo2 {
    char pad0[0xC];
    short xC;
    short xE;
    char pad10[0x4];
    int x14;
    int x18;
};

struct BtCityInfo3 {
    char pad0[0x2];
    short x2;
    short x4;
};

struct BtCityInfo4 {
    char pad0[0x2];
    short x2;
    short x4;
};

struct BtCityInfo5 {
    short x0;
    short x2;
    short x4;
    short x6;
};

struct BtCmapInfo {
    short x0;
    short x2;
};

struct BtCmapInfo2 {
    char pad0[0x18];
    BtRefInfo41 *x18;
    char pad1C[0x64];
    BtRefInfo30 *x80;
    char pad84[0x20];
    BtUnitwkInfo *xA4;
    BtUnitwkInfo *xA8;
    int xAC;
    char padB0[0x68];
    BtBuildInfo7 *x118;
};

struct BtCmapInfo3 {
    char pad0[0x2];
    short x2;
};

struct BtCounterInfo {
    char pad0[0x2];
    char x2;
    char pad3[0x1];
    unsigned char x4;
    char pad5[0x227];
    BtEnv x22C;
};

struct BtCounterInfo10 {
    char pad0[0x4];
    int x4;
};

struct BtCounterInfo12 {
    char pad0[0x4];
    int x4;
};

struct BtCounterInfo13 {
    char pad0[0x14];
    int x14;
    int x18;
};

struct BtCounterInfo2 {
    char pad0[0x22C];
    BtEnv x22C;
};

struct BtCounterInfo3 {
    char pad0[0x274];
    int x274;
};

struct BtCounterInfo4 {
    char pad0[0x4];
    int x4;
};

struct BtCounterInfo5 {
    char pad0[0x2];
    char x2;
    char pad3[0x1];
    unsigned char x4;
    char pad5[0x1FF];
    int x204;
    char pad208[0x24];
    BtEnv x22C;
};

struct BtCounterInfo6 {
    char pad0[0x224];
    int x224;
};

struct BtCounterInfo7 {
    char pad0[0x208];
    BtCounterInfo13 *x208;
};

struct BtCounterInfo8 {
    char pad0[0x4];
    int x4;
    char pad8[0xA4];
    int xAC;
};

struct BtCounterInfo9 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtCrossInfo {
    BtPos x0;
};

struct BtDamageInfo {
    short x0;
    unsigned short x2;  /* +0x2 */
    unsigned short x4;  /* +0x4 */
    short x6;  /* +0x6 */
    short x8;  /* +0x8 */
    char padA[0x2];
    int xC;  /* +0xC */
    unsigned char x10;  /* +0x10 */
    unsigned char x11;  /* +0x11 */
};

struct BtDataInfo {
    int x0;
    char pad4[0xC];
    BtPos x10;
    short x20;
    short x22;
    char pad24[0x4];
    short x28;
    short x2A;
};

struct BtDataInfo2 {
    float x0;
    float x4;  /* +0x4 */
    float x8;  /* +0x8 */
    float xC;  /* +0xC */
    float x10;  /* +0x10 */
    float x14;  /* +0x14 */
    float x18;  /* +0x18 */
    float x1C;  /* +0x1C */
};

struct BtDebugInfo {
    float x0;
    float x4;  /* +0x4 */
    float x8;  /* +0x8 */
    float xC;  /* +0xC */
    float x10;  /* +0x10 */
    float x14;  /* +0x14 */
    float x18;  /* +0x18 */
    float x1C;  /* +0x1C */
    float x20;  /* +0x20 */
    float x24;  /* +0x24 */
    float x28;  /* +0x28 */
    float x2C;  /* +0x2C */
    float x30;  /* +0x30 */
    float x34;  /* +0x34 */
    float x38;  /* +0x38 */
    float x3C;  /* +0x3C */
};

struct BtDebugInfo2 {
    int x0;
    int x4;
};

struct BtDebugInfo3 {
    BtPos x0;
};

struct BtDebugInfo4 {
    int x0;
    char pad4[0x10];
    int x14;
};

struct BtDebugInfo5 {
    int x0;
    char pad4[0x8];
    int xC;
    char pad10[0x4];
    int x14;
};

struct BtDefobjInfo {
    char pad0[0x60];
    BtPos x60;
    char pad70[0x34];
    BtCable *xA4;
};

struct BtDefobjInfo2 {
    int x0;
    char pad4[0xC];
    int x10;
};

struct BtDefobjInfo3 {
    char pad0[0x10];
    int x10[3];
};

struct BtDefobjInfo4 {
    char pad0[0x8];
    HHObject *x8;
    int xC;
};

struct BtDefobjInfo5 {
    int x0;
    int x4;
    int x8;
};

struct BtDemoInfo {
    char pad0[0x100];
    long x100;
};

struct BtDemoInfo2 {
    char pad0[0xE8];
    int xE8;
};

struct BtDemoInfo3 {
    char pad0[0x10];
    int x10;
    char pad14[0xE8];
    unsigned short xFC;
};

struct BtDemoInfo4 {
    int x0;
};

struct BtDemoInfo8 {
    int x0;
    int x4;
    int x8;
};

struct BtDemoInfo9 {
    int x0;
    int x4;
};

struct BtDemocInfo {
    int x0;
};

struct BtDemoscInfo {
    HHObject *x0;
    char pad4[0x4];
    int x8;
    int xC;
    HHObject *x10;
    HHObject *x14;
};

struct BtDemoskInfo {
    char pad0[0xC];
    int xC;
    int x10;
};

struct BtDemoskInfo2 {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
    int x28;  /* +0x28 */
    char pad2C[0x4];
    int x30;  /* +0x30 */
};

struct BtDemotInfo {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    BtDemotInfo *x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
    int x28;  /* +0x28 */
    int x2C;  /* +0x2C */
    int x30;  /* +0x30 */
};

struct BtDemotInfo2 {
    int x0;
    char pad4[0x4];
    BtEnv *x8;
};

struct BtDemotInfo3 {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
};

struct BtDemotInfo4 {
    int x0;
    int x4;
    int x8;
    int xC;
    int x10;
    int x14;
};

struct BtDemotInfo5 {
    int x0;
    int x4;
};

struct BtDemotInfo6 {
    int x0;
};

struct BtDemotInfo7 {
    int x0;
    int x4;
};

struct BtDemotInfo8 {
    int x0;
};

struct BtDomeInfo {
    BtPos x0;
};

struct BtEnemyInfo {
    short x0;
    short x2;
};

struct BtEnemyInfo2 {
    HHObject *x0;
    int x4;
    HHObject *x8;
    short xC;
};

struct BtEnemyInfo3 {
    int x0;
    char pad4[0x4];
    int x8;
};

struct BtEnemyInfo4 {
    short x0;
    short x2;
};

struct BtEnv11Info {
    char pad0[0x214];
    BtSmap *x214;
    int x218;
};

struct BtEnv2Info {
    char pad0[0x84];
    int x84;
};

struct BtEnv3Info {
    float x0;
    int x4;
    float x8;
    unsigned char xC;
};

struct BtEnv9Info {
    char pad0[0x20C];
    BtReport *x20C;
};

struct BtEnv9Info2 {
    char pad0[0x20C];
    BtReport *x20C;
};

struct BtEquipInfo {
    int x0;
    int x4;  /* +0x4 */
    float x8;  /* +0x8 */
    int xC;  /* +0xC */
    float x10;  /* +0x10 */
    float x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
};

struct BtEva2Info {
    char pad0[0x1C];
    short x1C;
};

struct BtEva2Info2 {
    char pad0[0x70];
    int x70;
    char pad74[0x34];
    BtRefInfo37 *xA8;
};

struct BtEva2Info3 {
    char pad0[0x70];
    int x70;
    char pad74[0x34];
    BtRefInfo38 *xA8;
};

struct BtEva2Info4 {
    char pad0[0x70];
    int x70;
    char pad74[0x34];
    BtRefInfo39 *xA8;
};

struct BtEva2Info5 {
    char pad0[0x40];
    int x40;
};

struct BtEva2Info6 {
    char pad0[0x40];
    int x40;
};

struct BtEva2Info7 {
    char pad0[0x40];
    int x40;
};

struct BtEva2Info8 {
    char pad0[0x19];
    char x19;
    char pad1A[0x26];
    int x40;
};

struct BtEvaInfo {
    char pad0[0x20];
    short x20;
    short x22;
    short x24;
    char pad26[0x4];
    short x2A;
    char pad2C[0x6];
    short x32;
    char pad34[0x3C];
    int x70;
};

struct BtEvaInfo2 {
    char pad0[0x14];
    char x14;
    char pad15[0x17];
    short x2C;
    char pad2E[0x12];
    int x40;
    char pad44[0x68];
    BtEnv *xAC;
};

struct BtEvaInfo3 {
    char pad0[0x4];
    int x4;
    int x8;
    char padC[0x14];
    short x20;
};

struct BtEvaInfo4 {
    BtPos x0;
};

struct BtEvent1Info {
    char pad0[0x4];
    int x4;
    char pad8[0x18];
    int x20;
};

struct BtEvent1Info2 {
    char pad0[0xC0];
    BtEvent2Info *xC0;
};

struct BtEvent1Info3 {
    char pad0[0x34];
    int x34;
    int x38;
};

struct BtEvent1Info4 {    /* 0x14 */
    int x0;
    char pad4[0x10];
};

struct BtEvent2Info {
    float x0;
    int x4;
    float x8;
    char padC[0x8];
    char x14;
};

struct BtEvent2Info10 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info11 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info12 {
    char pad0[0x10];
    int x10;
};

struct BtEvent2Info13 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info14 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info15 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info16 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info17 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info18 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info19 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info2 {
    char pad0[0x4];
    int x4;
    char pad8[0x1C];
    short x24;
};

struct BtEvent2Info20 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info21 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info22 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info23 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info24 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info25 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info26 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info27 {
    char pad0[0x4];
    int x4;
};

struct BtEvent2Info28 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info29 {
    int x0;
    int x4;
    int x8;
};

struct BtEvent2Info30 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info32 {
    int x0;
};

struct BtEvent2Info4 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info5 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info6 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info7 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info8 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvent2Info9 {
    char pad0[0x4];
    int x4;
    char pad8[0x4];
    int xC;
};

struct BtEvfuncInfo {
    int x0;
    char pad4[0x4];
    BtEnv *x8;
    char padC[0x10];
    int x1C;
};

struct BtEvfuncInfo10 {
    char pad0[0x8];
    BtEnv *x8;
    BtUobj *xC;
    char pad10[0x4];
    int x14;
};

struct BtEvfuncInfo11 {
    int x0;
    char pad4[0x4];
    int x8;
};

struct BtEvfuncInfo12 {
    int x0;
    char pad4[0x4];
    BtEnv *x8;
};

struct BtEvfuncInfo13 {
    char pad0[0x8];
    BtEnv *x8;
};

struct BtEvfuncInfo14 {
    char pad0[0xC0];
    BtUnit *xC0;
};

struct BtEvfuncInfo15 {
    int x0;
    char pad4[0x98];
    BtUnit *x9C;
    char padA0[0xC];
    int xAC;
};

struct BtEvfuncInfo16 {
    char pad0[0x8];
    BtEnv *x8;
};

struct BtEvfuncInfo17 {
    char pad0[0x8];
    BtEnv *x8;
};

struct BtEvfuncInfo18 {
    char pad0[0x8];
    BtEnv *x8;
};

struct BtEvfuncInfo2 {
    char pad0[0x8];
    BtEnv *x8;
    char padC[0x10];
    int x1C;
    char pad20[0x14];
    int x34;
    int x38;
    int x3C;
};

struct BtEvfuncInfo20 {
    char pad0[0x8];
    BtEnv *x8;
    char padC[0x20];
    int x2C;
};

struct BtEvfuncInfo21 {
    char pad0[0x8];
    BtEnv *x8;
    char padC[0x20];
    BtUnit *x2C;
};

struct BtEvfuncInfo22 {
    char pad0[0x8];
    BtEnv *x8;
    char padC[0x10];
    int x1C;
    int x20;
    char pad24[0x8];
    BtRefInfo23 *x2C;
};

struct BtEvfuncInfo23 {
    char pad0[0x1C];
    int x1C;
    int x20;
    char pad24[0x8];
    BtUnit *x2C;
};

struct BtEvfuncInfo24 {
    int x0;
    char pad4[0x4];
    BtEnv *x8;
};

struct BtEvfuncInfo25 {
    int x0;
    char pad4[0x4];
    BtEnv *x8;
};

struct BtEvfuncInfo26 {
    char pad0[0x2C];
    BtUnit *x2C;
};

struct BtEvfuncInfo27 {
    char pad0[0x8];
    BtEnv *x8;
    char padC[0x20];
    BtUnit *x2C;
};

struct BtEvfuncInfo28 {
    char pad0[0x2C];
    BtUnit *x2C;
};

struct BtEvfuncInfo29 {
    int x0;
    char pad4[0x4];
    BtEnv *x8;
};

struct BtEvfuncInfo3 {
    char pad0[0xC0];
    BtUnit *xC0;
};

struct BtEvfuncInfo30 {
    char pad0[0x8];
    BtRefInfo24 *x8;
};

struct BtEvfuncInfo31 {
    char pad0[0x8];
    BtEnv *x8;
};

struct BtEvfuncInfo32 {
    char pad0[0x8];
    BtEnv *x8;
};

struct BtEvfuncInfo33 {
    char pad0[0x8];
    BtEnv *x8;
};

struct BtEvfuncInfo34 {
    char pad0[0x8];
    BtEnv *x8;
};

struct BtEvfuncInfo35 {
    char pad0[0x1C];
    int x1C;
    char pad20[0xC];
    HHObject *x2C;
};

struct BtEvfuncInfo36 {
    BtPos x0;
};

struct BtEvfuncInfo4 {
    char pad0[0x64];
    float x64;
    char pad68[0x34];
    BtRefInfo18 *x9C;
};

struct BtEvfuncInfo5 {
    char pad0[0x34];
    int x34;
    HHObject *x38;
    HHObject *x3C;
};

struct BtEvfuncInfo6 {
    char pad0[0x1C];
    int x1C;
    char pad20[0x4];
    BtMapInfo2 *x24;
    int x28;
};

struct BtEvfuncInfo7 {
    char pad0[0x8];
    BtRefInfo19 *x8;
};

struct BtEvfuncInfo8 {
    char pad0[0xC];
    BtStat *xC;
    char pad10[0x8];
    int x18;
    int x1C;
};

struct BtEvfuncInfo9 {
    int x0;
    char pad4[0x4];
    BtEnv *x8;
    BtUobj *xC;
};

struct BtFlagInfo {
    int x0;
    int x4;
    int x8;
    int xC;
};

struct BtFlagInfo2 {
    char pad0[0xC];
    int xC;
};

struct BtFlowInfo {
    char pad0[0xD4];
    int xD4;
};

struct BtGaugeInfo {
    int x0;
    float x4;
    int x8;
    BtRefInfo50 *xC;
    int x10;
};

struct BtGaugeInfo2 {
    char pad0[0x8];
    int x8;
};

struct BtGaugeInfo3 {
    char pad0[0x8];
    int x8;
    int xC;
};

struct BtGaugeInfo4 {
    char pad0[0x8];
    HHObject *x8;
    HHObject *xC;
};

struct BtGaugeInfo5 {
    char pad0[0x8];
    int x8;
};

struct BtGaugeInfo6 {
    char pad0[0x8];
    HHObject *x8;
    HHObject *xC;
};

struct BtGaugeInfo7 {
    char pad0[0x4];
    unsigned short x4;
    unsigned short x6;
};

struct BtGeofroInfo {
    int x0;
    int x4;
    int x8;
    char padC[0x4];
    int x10;
};

struct BtGuideInfo {
    BtPos *x0;
    BtPos *x4;
    float x8;
    BtRefInfo65 *xC;
    HHObject *x10;
};

struct BtGuideInfo2 {
    char pad0[0xC];
    int xC;
    int x10;
};

struct BtIm319Info {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    char pad14[0x8];
    int x1C;  /* +0x1C */
    char pad20[0x4];
    int x24;  /* +0x24 */
    int x28;  /* +0x28 */
};

struct BtIm319Info2 {
    int x0;
    short x4;
    short x6;
};

struct BtIm319Info3 {
    int x0;
    short x4;
};

struct BtIm660Info {
    int x0;
    int x4;
    short x8;
    short xA;
    short xC;
    BtPresent xE[4];
};

struct BtImtextInfo {
    int x0;
    int x4;
    int x8;
};

struct BtIm660Info2 {
    int x0;
    int x4;  /* +0x4 */
    short x8;  /* +0x8 */
    short xA;  /* +0xA */
    char padC[0x12];
    short x1E;  /* +0x1E */
    char pad20[0x4];
    BtImtextInfo x24;  /* +0x24 */
    int x30;  /* +0x30 */
    int x34;  /* +0x34 */
    int x38;  /* +0x38 */
    int x3C;  /* +0x3C */
};

struct BtIm660Info3 {
    char pad0[0x20];
    BtWork *x20;
};

struct BtIm660Info4 {
    unsigned short x0;
};

struct BtIm660Info5 {
    char *x0;
    int x4;
};

struct BtImInfo {
    int x0;
};

struct BtImInfo10 {
    char pad0[0x4];
    BtEnv *x4;
    int x8;
    int xC;
    int x10;
};

struct BtImInfo11 {
    int x0;
    int x4;
    BtReport *x8;
    int xC;
};

struct BtImInfo2 {
    int x0;
    char pad4[0x4];
    int x8;
    int xC;
    int x10;
    BtRefInfo14 *x14;
};

struct BtImInfo3 {
    char pad0[0x4];
    BtEnv *x4;
    int x8;
    int xC;
    char pad10[0x4];
    int x14;
};

struct BtImInfo4 {
    char pad0[0xC];
    int xC;
    char pad10[0x9C];
    BtRefInfo13 *xAC;
};

struct BtImInfo5 {
    int x0;
    BtEnv *x4;
    int x8;
    int xC;
    int x10;
    BtEvaInfo3 *x14;
};

struct BtImInfo6 {
    char pad0[0x4];
    BtEnv *x4;
    int x8;
    int xC;
};

struct BtImInfo7 {
    char pad0[0x4];
    BtEnv *x4;
    int x8;
    int xC;
};

struct BtImInfo8 {
    char pad0[0x4];
    BtEnv *x4;
    int x8;
    int xC;
};

struct BtImInfo9 {
    char pad0[0x4];
    BtEnv *x4;
    int x8;
};

struct BtImtextInfo3 {
    int x0;
    int x4;
    BtPos x8;
    int x18;
    char x1C;
};

struct BtInfoInfo {
    BtRefInfo *x0;
    int x4;
    BtEnv *x8;
};

struct BtInfoInfo10 {
    char pad0[0x4];
    int x4;
};

struct BtInfoInfo11 {
    char pad0[0x56];
    short x56;
    short x58;
    char pad5A[0x4C];
    short xA6;
    short xA8;
};

struct BtInfoInfo12 {
    short x0;
    short x2;
    short x4;
    short x6;
};

struct BtInfoInfo13 {
    short x0;
    short x2;
    short x4;
    short x6;
};

struct BtInfoInfo2 {
    int x0;
    short x4;
    short x6;
    short x8;
    short xA;
};

struct BtInfoInfo4 {
    HHObject *x0;
    HHObject *x4;
};

struct BtInfoInfo5 {
    char pad0[0x4];
    int x4;
};

struct BtInfoInfo6 {
    int x0;
    int x4;  /* +0x4 */
    BtInfoInfo6 *x8;  /* +0x8 */
    float xC;  /* +0xC */
    short x10;  /* +0x10 */
    short x12;  /* +0x12 */
    short x14;  /* +0x14 */
    short x16;  /* +0x16 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    unsigned short x20;  /* +0x20 */
};

struct BtInfoInfo7 {
    HHObject *x0;
    HHObject *x4;
};

struct BtInfoInfo8 {
    int x0;
    int x4;
};

struct BtIsrafeInfo {
    int x0;
    int x4;
};

struct BtKaworuInfo {
    int x0;
    short x4;
    short x6;
    char pad8[0x2];
    short xA;
};

struct BtKiraInfo2 {
    int x0;
    int x4;  /* +0x4 */
    int x8[5];  /* +0x8 */
    int x1C[5];  /* +0x1C */
    int x30;  /* +0x30 */
    int x34;  /* +0x34 */
    int x38;  /* +0x38 */
    int x3C;  /* +0x3C */
    int x40;  /* +0x40 */
};

struct BtKiraInfo3 {
    int x0;
    int x4;
    int x8;
};

struct BtKiraInfo4 {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    char padC[0x24];
    int x30;  /* +0x30 */
    int x34;  /* +0x34 */
    int x38;  /* +0x38 */
    int x3C;  /* +0x3C */
    int x40;  /* +0x40 */
};

struct BtKiraInfo5 {
    char pad0[0x38];
    int x38;
};

struct BtKiraInfo6 {
    char pad0[0x3C];
    int x3C;
};

struct BtKiraInfo7 {
    char pad0[0x40];
    int x40;
};

struct BtKiraInfo8 {
    int x0;
    int x4;
    int x8;
};

struct BtLaughInfo {
    BtUnit *x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    float x10;  /* +0x10 */
    float x14;  /* +0x14 */
    float x18;  /* +0x18 */
    float x1C;  /* +0x1C */
    float x20;  /* +0x20 */
};

struct BtLaughInfo2 {
    char pad0[0x4];
    int x4;
    int x8;
    int xC;
    float x10;
};

struct BtMainInfo {
    char pad0[0x8];
    int x8;
    char padC[0x1];
    char xD;
    char padE[0x36];
    int x44;
    int x48;
    int x4C;
};

struct BtMapInfo {
    BtUnit *x0;
    int x4;  /* +0x4 */
    short x8;  /* +0x8 */
    short xA;  /* +0xA */
    short xC;  /* +0xC */
    short xE;  /* +0xE */
    char pad10[0x38];
    short x48;  /* +0x48 */
    short x4A;  /* +0x4A */
    short x4C;  /* +0x4C */
    short x4E;  /* +0x4E */
    char pad50[0x4];
    char x54;  /* +0x54 */
    char x55;  /* +0x55 */
    char pad56[0x32];
    int x88;  /* +0x88 */
};

struct BtMapInfo10 {
    char pad0[0x4];
    char x4;
    char pad5[0xF];
    int x14;
};

struct BtMapInfo11 {
    char pad0[0x120];
    int x120;
};

struct BtMapInfo12 {
    char pad0[0x14];
    int x14;
};

struct BtMapInfo13 {
    char pad0[0x14];
    int x14;
};

struct BtMapInfo14 {
    char pad0[0x14];
    HHObject *x14;
    HHObject *x18;
};

struct BtMapInfo15 {
    BtMapInfo15 *x0;
};

struct BtMapInfo16 {
    int x0;
    char x4;  /* +0x4 */
    char pad5[0x7];
    int xC;  /* +0xC */
    char pad10[0x8];
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    short x20;  /* +0x20 */
    char pad22[0x2];
    short x24;  /* +0x24 */
    short x26;  /* +0x26 */
};

struct BtMapInfo17 {
    char pad0[0xC];
    int xC;
    int x10;
    int x14;
    int x18;
    char pad1C[0x104];
    BtMapInfo *x120;
};

struct BtMapInfo18 {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct BtMapInfo19 {
    char pad0[0x4];
    int x4;
    char pad8[0x34];
    BtRefInfo55 *x3C;
    float x40;
    float x44;
};

struct BtMapInfo2 {
    char pad0[0x4];
    int x4;  /* +0x4 */
    char pad8[0x4];
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    HHObject *x14;  /* +0x14 */
    BtRefInfo53 *x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    char pad20[0x2];
    short x22;  /* +0x22 */
    int x24;  /* +0x24 */
    int x28;  /* +0x28 */
    char pad2C[0x74];
    int xA0;  /* +0xA0 */
    char padA4[0x7C];
    int x120;  /* +0x120 */
};

struct BtMapInfo20 {
    long x0;
    long x8;
};

struct BtMapInfo3 {
    char pad0[0x14];
    int x14;
    char pad18[0x108];
    BtMapInfo *x120;
};

struct BtMapInfo4 {
    char pad0[0x8];
    float x8;
    char padC[0x8];
    HHObject *x14;
};

struct BtMapInfo5 {
    char pad0[0x10];
    int x10;
};

struct BtMapInfo6 {
    char pad0[0x14];
    BtMapInfo7 *x14;
};

struct BtMapInfo7 {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct BtMapInfo8 {
    int x0;
    char pad4[0x10];
    int x14;
    char pad18[0x8];
    short x20;
};

struct BtMapInfo9 {
    char pad0[0x120];
    int x120;
};

struct BtMemoryInfo {
    char pad0[0xC];
    int xC;
};

struct BtMemoryInfo2 {
    char pad0[0x4];
    int x4;
};

struct BtMemoryInfo3 {
    char pad0[0x8];
    int x8;
};

struct BtMemoryInfo4 {
    char pad0[0x10];
    unsigned short x10;
    short x12;
    float x14;
};

struct BtMiscInfo2 {
    int x0;
};

struct BtMiscInfo3 {
    float x0;
    int x4;
};

struct BtMiscInfo4 {
    short x0;
    short x2;
};

struct BtMiscInfo5 {
    short x0;
    short x2;
};

struct BtMissi4Info {
    int x0;
    int x4;
    int x8;
    int xC;
    char pad10[0x8];
    int x18;
    BtRefInfo2 *x1C;
};

struct BtMissi4Info2 {
    int x0;
    int x4;
    int x8;
    HHObject *xC;
    char pad10[0x8];
    int x18;
    BtRefInfo3 *x1C;
};

struct BtMissi4Info3 {    /* 0x20 */
    int x0;
    int x4;
    int x8;
    int xC;
    BtWork *x10;
    char pad14[0xC];
};

struct BtMmdlInfo {
    int x0;
    int x4;
    char pad8[0x50];
    int x58;
};

struct BtMmdlInfo2 {
    int x0;
    int x4;
    char pad8[0x48];
    int x50;
    int x54;
    BtMapInfo *x58;
};

struct BtMmdlInfo3 {
    int x0;
    int x4;
    short x8;
    short xA;
    short xC;
    short xE;
};

struct BtMmdlInfo4 {
    int x0;
    int x4;
    char pad8[0x8];
    short x10;
    short x12;
    short x14;
    unsigned short x16;
};

struct BtNpcevaInfo {
    char pad0[0x118];
    BtBuild *x118;
    char pad11C[0xF0];
    int x20C;
};

struct BtNpcevaInfo2 {
    char pad0[0x28];
    int x28;
};

struct BtNpcevaInfo3 {
    BtUnit *x0;
    char pad4[0x34];
    int x38;
    int x3C;
    float x40;
    int x44;
    char pad48[0x24];
    int x6C;
};

struct BtNpcevaInfo6 {
    BtUnit *x0;
    char pad4[0x3C];
    float x40;
    int x44;
};

struct BtNpcevaInfo7 {
    char pad0[0x74];
    int x74;
    int x78;
};

struct BtNpcevaInfo8 {
    BtUnit *x0;
    char pad4[0x60];
    int x64;
};

struct BtOpera1Info10 {
    HHObject *x0[3];
    int xC;
    int x10;
};

struct BtOpera1Info11 {
    unsigned short x0;
    unsigned short x2;
};

struct BtOpera1Info12 {
    char *x0;
    char pad4[0x4];
    int x8;
};

struct BtOpera1Info2 {
    HHObject *x0;
    char pad4[0xC];
    int x10;  /* +0x10 */
    char pad14[0x4];
    char x18;  /* +0x18 */
    char pad19[0xB];
    BtOpera1Info x24;  /* +0x24 */
    char pad34[0x30];
    int x64;  /* +0x64 */
    int x68;  /* +0x68 */
    char pad6C[0x8];
    BtOpera1Info x74;  /* +0x74 */
};

struct BtOpera1Info3 {
    int x0;
    int x4;  /* +0x4 */
    char pad8[0x10];
    char x18;  /* +0x18 */
    char pad19[0xB];
    int x24;  /* +0x24 */
    char pad28[0x4C];
    int x74;  /* +0x74 */
    char pad78[0xC];
    BtSel x84;  /* +0x84 */
    int xCC;  /* +0xCC */
    int xD0;  /* +0xD0 */
    int xD4;  /* +0xD4 */
    int xD8;  /* +0xD8 */
    int xDC;  /* +0xDC */
};

struct BtOpera1Info4 {
    int x0;
    char pad4[0xD4];
    int xD8;
    int xDC;
};

struct BtOpera1Info5 {
    int x0;
};

struct BtOpera1Info6 {
    char pad0[0x1];
    char x1;
    char pad2[0x206];
    int x208;
};

struct BtOpera1Info7 {
    char pad0[0x15];
    char x15;
};

struct BtOpera1Info8 {
    short x0;
    short x2;
};

struct BtOpera1Info9 {
    HHObject *x0;
    HHObject *x4;
    HHObject *x8;
};

struct BtPcmisInfo {
    BtUnit *x0;
    BtUnit *x4;
    char pad8[0xB0];
    int xB8;
    BtUnit *xBC[16];
};

struct BtPcmisInfo2 {
    char pad0[0x4];
    BtUnit *x4;
};

struct BtPcmisInfo3 {
    char pad0[0x4];
    BtUnit *x4;
    char pad8[0xC8];
    BtPos xD0;
    int xE0;
};

struct BtPcmisInfo4 {    /* 0x110 */
    int x0;
    int x4;
    int x8;
    char padC[0x104];
};

struct BtPcmisInfo5 {
    int x0;
    int x4;
    int x8;
};

struct BtPcmisInfo6 {
    BtRefInfo9 *x0;
    char pad4[0x24];
    int x28;
};

struct BtPcmisInfo7 {
    char pad0[0x2C];
    short x2C;
    char pad2E[0x12];
    int x40;
};

struct BtPcmisInfo8 {
    char pad0[0x4];
    BtRefInfo10 *x4;
};

struct BtPoslistInfo {
    short x0;
    short x2;
    char pad4[0xC];
    BtPos x10[16];
};

struct BtPoslistInfo2 {
    short x0;
    short x2;
};

struct BtPrimInfo {
    unsigned short x0;
    unsigned short x2;
    short x4;
    short x6;
};

struct BtPrimInfo2 {
    unsigned short x0;
    unsigned short x2;
    short x4;
    short x6;
};

struct BtRefInfo {
    char pad0[0x4];
    short x4;
};

struct BtRefInfo10 {
    char pad0[0x14];
    char x14;
    char pad15[0x93];
    BtRefInfo11 *xA8;
};

struct BtRefInfo11 {
    char pad0[0x28];
    int x28;  /* +0x28 */
    char pad2C[0x20];
    int x4C;  /* +0x4C */
    float x50;  /* +0x50 */
    char pad54[0x4];
    float x58;  /* +0x58 */
    char pad5C[0x8];
    int x64;  /* +0x64 */
    int x68;  /* +0x68 */
    char pad6C[0x5C];
    int xC8;  /* +0xC8 */
    int xCC;  /* +0xCC */
    char padD0[0x10];
    int xE0;  /* +0xE0 */
    BtRefInfo12 *xE4;  /* +0xE4 */
};

struct BtRefInfo12 {
    char pad0[0x2];
    short x2;
};

struct BtRefInfo13 {
    char pad0[0x4];
    char x4;
};

struct BtRefInfo14 {
    char pad0[0x16];
    char x16;
};

struct BtRefInfo18 {
    char pad0[0x60];
    BtPos x60;
};

struct BtRefInfo19 {
    char pad0[0x9C];
    HHObject *x9C;
};

struct BtRefInfo2 {
    char pad0[0x4];
    short x4;
};

struct BtRefInfo22 {
    char pad0[0x1C];
    short x1C;
    char pad1E[0x4];
    short x22;
    char pad24[0x4];
    short x28;
    char pad2A[0x56];
    BtRefInfo26 *x80;
};

struct BtRefInfo23 {
    char pad0[0x98];
    BtUobj *x98;
};

struct BtRefInfo24 {
    char pad0[0x9C];
    HHObject *x9C;
};

struct BtRefInfo26 {
    char pad0[0x44];
    BtGaugeInfo6 *x44;
};

struct BtRefInfo3 {
    char pad0[0x4];
    short x4;
};

struct BtRefInfo30 {
    BtUnitwkInfo *x0;
    int x4;
};

struct BtRefInfo31 {
    char pad0[0x4];
    int x4;
};

struct BtRefInfo32 {
    char pad0[0x4];
    int x4;
    char pad8[0x8];
    short x10;
    char pad12[0x2];
    short x14;
};

struct BtRefInfo34 {
    char pad0[0x14];
    char x14;
};

struct BtRefInfo36 {
    char x0;
    char x1;
    short x2;
    short x4;
};

struct BtRefInfo37 {
    char pad0[0x40];
    float x40;
    int x44;
};

struct BtRefInfo38 {
    char pad0[0x40];
    float x40;
    int x44;
};

struct BtRefInfo39 {
    char pad0[0x40];
    float x40;
    int x44;
};

struct BtRefInfo41 {
    char pad0[0x4];
    BtCmapInfo2 *x4;
    short x8;
    short xA;
    short xC;
    short xE;
};

struct BtRefInfo42 {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct BtRefInfo43 {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct BtRefInfo47 {
    unsigned short x0;
    short x2;
    int x4;
};

struct BtRefInfo5 {
    char pad0[0x66];
    short x66;
    char pad68[0x74];
    BtRefInfo7 *xDC;
};

struct BtRefInfo50 {
    char pad0[0xD0];
    int xD0;
    char padD4[0x14];
    BtGaugeInfo *xE8;
};

struct BtRefInfo52 {
    int x0;
    HHObject *x4;
    HHObject *x8;
    int xC;
    int x10;
    int x14;
};

struct BtRefInfo53 {
    char pad0[0xE8];
    BtMapInfo2 *xE8;
};

struct BtRefInfo54 {
    char pad0[0x10];
    BtPos x10;
};

struct BtRefInfo55 {
    char pad0[0x24];
    unsigned short x24;
    unsigned short x26;
};

struct BtRefInfo57 {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct BtRefInfo65 {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct BtRefInfo66 {
    char pad0[0x4];
    HHObject *x4;
    int x8;
    int xC;
    char pad10[0x8];
    int x18;
};

struct BtRefInfo68 {
    char pad0[0xC];
    int xC;
};

struct BtRefInfo69 {
    int x0;
    char pad4[0x4];
    int x8;
    int xC;
};

struct BtRefInfo7 {
    char pad0[0xC];
    short xC;
};

struct BtRefInfo9 {
    char pad0[0x14];
    char x14;
};

struct BtReportInfo {
    char pad0[0x14];
    int x14;
    int x18;
    int x1C;
};

struct BtReportInfo2 {
    char pad0[0x4];
    int x4;  /* +0x4 */
    char pad8[0x10];
    int x18;  /* +0x18 */
    char pad1C[0x44];
    int x60;  /* +0x60 */
    int x64;  /* +0x64 */
    int x68;  /* +0x68 */
    int x6C;  /* +0x6C */
    int x70;  /* +0x70 */
    int x74;  /* +0x74 */
    int x78;  /* +0x78 */
    int x7C;  /* +0x7C */
};

struct BtReportInfo3 {
    char x0;
    char pad1[0x7];
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
    int x28;  /* +0x28 */
    char pad2C[0xC];
    int x38;  /* +0x38 */
    char pad3C[0x1C];
    int x58;  /* +0x58 */
    int x5C;  /* +0x5C */
};

struct BtReportInfo4 {
    char x0;
};

struct BtResultInfo {
    char pad0[0x4];
    int x4;
};

struct BtResultInfo2 {
    int x0;
    int x4;
    int x8;
    int xC;
    char pad10[0x4];
    int x14;
};

struct BtResultInfo3 {
    char pad0[0x10];
    int x10;
};

struct BtResultInfo4 {
    int x0;
    char pad4[0x14];
    int x18;
};

struct BtRingInfo {
    char pad0[0xE4];
    BtRefInfo68 *xE4;
};

struct BtSightInfo {
    char pad0[0xE8];
    BtRefInfo52 *xE8;
};

struct BtSimulaInfo {
    char pad0[0x10];
    int x10;
    char pad14[0xFC];
    int x110;
};

struct BtSmapInfo {
    char pad0[0x4];
    int x4;
    char pad8[0x8];
    int x10;
    int x14;
    char pad18[0x4];
    int x1C;
    char pad20[0x4];
    HHObject *x24;
    char pad28[0x30];
    int x58;
};

struct BtSmapInfo2 {
    char pad0[0x4];
    HHObject *x4;
};

struct BtSmapInfo3 {
    char pad0[0xE8];
    BtRefInfo66 *xE8;
};

struct BtSnapInfo {
    char pad0[0x78];
    float x78;
};

struct BtSnapInfo2 {
    char pad0[0x68];
    float x68;
    char pad6C[0x3C];
    BtSnapInfo *xA8;
};

struct BtStatInfo {
    unsigned char x0;
    char pad1[0xA7];
    int xA8;
    int xAC;
    int xB0;
    int xB4;
    int xB8;
};

struct BtStatInfo2 {
    int x0;
    int x4;
    int x8;
    int xC;
};

struct BtStatInfo3 {
    int x0;
    int x4;
    int x8;
    int xC;
};

struct BtStatInfo4 {
    char pad0[0x4];
    HHObject *x4;
};

struct BtStatInfo5 {
    long x0;
    long x8;
};

struct BtStatInfo6 {
    char pad0[0x4];
    BtStatInfo7 *x4;
};

struct BtStatInfo7 {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct BtStatInfo8 {
    char pad0[0xB8];
    int xB8;
};

struct BtStatInfo9 {
    int x0;
    int x4;
};

struct BtStudyInfo {    /* 0x80 */
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
    int x28;  /* +0x28 */
    int x2C;  /* +0x2C */
    int x30;  /* +0x30 */
    int x34;  /* +0x34 */
    int x38;  /* +0x38 */
    int x3C;  /* +0x3C */
    int x40;  /* +0x40 */
    int x44;  /* +0x44 */
    int x48;  /* +0x48 */
    int x4C;  /* +0x4C */
    int x50;  /* +0x50 */
    int x54;  /* +0x54 */
    int x58;  /* +0x58 */
    int x5C;  /* +0x5C */
    int x60;  /* +0x60 */
    int x64;  /* +0x64 */
    int x68;  /* +0x68 */
    int x6C;  /* +0x6C */
    int x70;  /* +0x70 */
    int x74;  /* +0x74 */
    int x78;  /* +0x78 */
    char pad7C[0x4];
};

struct BtStudyInfo10 {
    int x0;
    int x4;
    int x8;
    int xC;
    int x10;
    int x14;
};

struct BtStudyInfo2 {
    int x0;
    int x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    int x18;  /* +0x18 */
    int x1C;  /* +0x1C */
    int x20;  /* +0x20 */
    int x24;  /* +0x24 */
    int x28;  /* +0x28 */
    int x2C;  /* +0x2C */
    int x30;  /* +0x30 */
    int x34;  /* +0x34 */
    int x38;  /* +0x38 */
    int x3C;  /* +0x3C */
    int x40;  /* +0x40 */
    int x44;  /* +0x44 */
    int x48;  /* +0x48 */
    int x4C;  /* +0x4C */
    int x50;  /* +0x50 */
    int x54;  /* +0x54 */
    int x58;  /* +0x58 */
    int x5C;  /* +0x5C */
    int x60;  /* +0x60 */
    int x64;  /* +0x64 */
    int x68;  /* +0x68 */
    int x6C;  /* +0x6C */
    int x70;  /* +0x70 */
    int x74;  /* +0x74 */
    int x78;  /* +0x78 */
};

struct BtStudyInfo3 {
    HHObject *x0;
    HHObject *x4;
};

struct BtStudyInfo4 {
    HHObject *x0;
    char pad4[0x4];
    HHObject *x8;  /* +0x8 */
    HHObject *xC;  /* +0xC */
    HHObject *x10;  /* +0x10 */
    char pad14[0x4];
    HHObject *x18;  /* +0x18 */
    HHObject *x1C;  /* +0x1C */
    HHObject *x20;  /* +0x20 */
};

struct BtStudyInfo5 {
    HHObject *x0;
    char pad4[0x20];
    HHObject *x24;
    HHObject *x28;
    HHObject *x2C;
    HHObject *x30;
    HHObject *x34;
};

struct BtStudyInfo6 {
    char pad0[0x4];
    HHObject *x4;  /* +0x4 */
    char pad8[0x30];
    HHObject *x38;  /* +0x38 */
    HHObject *x3C;  /* +0x3C */
    HHObject *x40;  /* +0x40 */
    HHObject *x44;  /* +0x44 */
    HHObject *x48;  /* +0x48 */
    HHObject *x4C;  /* +0x4C */
    HHObject *x50;  /* +0x50 */
};

struct BtStudyInfo7 {
    char pad0[0x4];
    HHObject *x4;  /* +0x4 */
    char pad8[0xC];
    HHObject *x14;  /* +0x14 */
    HHObject *x18;  /* +0x18 */
    HHObject *x1C;  /* +0x1C */
    char pad20[0x34];
    HHObject *x54;  /* +0x54 */
    HHObject *x58;  /* +0x58 */
    HHObject *x5C;  /* +0x5C */
    HHObject *x60;  /* +0x60 */
};

struct BtStudyInfo8 {
    char pad0[0x4];
    HHObject *x4;
    char pad8[0xC];
    HHObject *x14;
    char pad18[0x4C];
    HHObject *x64;
    HHObject *x68;
};

struct BtStudyInfo9 {
    char pad0[0x4];
    HHObject *x4;  /* +0x4 */
    char pad8[0xC];
    HHObject *x14;  /* +0x14 */
    HHObject *x18;  /* +0x18 */
    HHObject *x1C;  /* +0x1C */
    char pad20[0x4C];
    HHObject *x6C;  /* +0x6C */
    HHObject *x70;  /* +0x70 */
    HHObject *x74;  /* +0x74 */
    HHObject *x78;  /* +0x78 */
};

struct BtSubtexInfo {
    int x0;
    int x4;
};

struct BtTabenvInfo {
    BtPos x0;
};

struct BtTabenvInfo2 {
    BtPos x0;
};

struct BtTabenvInfo3 {
    BtPos x0;
};

struct BtTabenvInfo4 {
    BtEnv *x0;
    BtWork *x4;  /* +0x4 */
    int x8;  /* +0x8 */
    int xC;  /* +0xC */
    int x10;  /* +0x10 */
    int x14;  /* +0x14 */
    BtUnit *x18;  /* +0x18 */
    BtUnit *x1C;  /* +0x1C */
    BtUnit *x20;  /* +0x20 */
    BtEff *x24;  /* +0x24 */
    BtKaworu *x28;  /* +0x28 */
    int x2C;  /* +0x2C */
    int x30;  /* +0x30 */
    HHObject *x34;  /* +0x34 */
    HHObject *x38;  /* +0x38 */
    HHObject *x3C;  /* +0x3C */
    HHObject *x40;  /* +0x40 */
    int x44;  /* +0x44 */
    HHObject *x48;  /* +0x48 */
    HHLight *x4C;  /* +0x4C */
    HHCamera *x50;  /* +0x50 */
    HHObject *x54;  /* +0x54 */
    int x58;  /* +0x58 */
};

struct BtTabenvInfo5 {
    char pad0[0x80];
    BtPos x80;
    char pad90[0x74];
    int x104;
};

struct BtTabrisInfo {
    BtUnit *x0;
    BtLaughInfo x4;
    char pad28[0x4];
    float x2C;
};

struct BtUlistInfo2 {
    int x0;
    int x4;
    char pad8[0x4C];
    int x54;
    char pad58[0x4C];
    float xA4;
    int xA8;
};

struct BtUlistInfo3 {
    int x0;
    int x4;
};

struct BtUlogInfo {
    char pad0[0x4];
    int x4;
    int x8;
};

struct BtUnitInfo {
    char pad0[0x80];
    BtUobj *x80;
    char pad84[0x10];
    short x94;
    short x96;
};

struct BtUnitInfo2 {
    int x0;
    float x4;
};

struct BtUnitInfo3 {
    int x0;
    float x4;
};

struct BtUnitInfo4 {
    char pad0[0x4];
    int x4;
    char pad8[0x1A];
    short x22;
    char pad24[0x4];
    short x28;
};

struct BtUnitstInfo {
    BtRefInfo34 *x0;
    char pad4[0x44];
    int x48;
};

struct BtUnitstInfo2 {
    int x0;
    char pad4[0x5C];
    int x60;
};

struct BtUnitstInfo3 {
    BtUnit *x0;
    BtInfoInfo6 *x4;
    int x8;
    float xC;
};

struct BtUnitwkInfo {
    BtRefInfo31 *x0;
    int x4;
    char pad8[0x58];
    BtPos x60;
    char pad70[0x1C];
    int x8C;
};

struct BtUobjInfo {
    char pad0[0xC];
    HHObject *xC;
};

struct BtUobjInfo2 {
    long x0;
    long x8;
};

struct BtUobjInfo3 {
    short x0;
};

struct BtVirtuaInfo {
    BtUnitData *x0;
    int x4;
};

struct BtVirtuaInfo2 {
    char pad0[0x4];
    short x4;
    char pad6[0x2];
    int x8;
    char padC[0x8];
    int x14;
    char pad18[0x98];
    int xB0;
};

struct BtVirtuaInfo4 {
    char pad0[0x4];
    short x4;
    char pad6[0x2];
    int x8;
    char padC[0xA4];
    int xB0;
    char padB4[0x14];
    int xC8;
    int xCC;
};

struct BtVunitInfo {
    char pad0[0x10];
    int x10;
    int x14;
};

struct BtVunitInfo2 {
    char pad0[0x4];
    int x4;
    int x8;
    char padC[0xA];
    char x16;
    char pad17[0x9];
    short x20;
    char pad22[0x1E];
    int x40;
};

struct BtVunitInfo3 {
    char pad0[0x10];
    HHObject *x10;
    HHObject *x14;
    BtVunitInfo2 *x18;
    int x1C;
};

struct BtMenu {
    char *x0;
    void (*x4)(void);
};

#endif
