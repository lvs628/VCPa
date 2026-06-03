#include "Config.h"
#include "net.h"
#include "SetVarFSA.h"
#include <TAppProcesses.h>        
#include "./FsaExampl/Engee/TrafficLigths/FLightEasy.h"
#include "./FsaExampl/Engee/TrafficLigths/FCrossEasy.h"
#include "./FsaExampl/Engee/TrafficLigths/FCommonDecoder.h"

FLightEasy *pFLightEasy_1;
FLightEasy *pFLightEasy_2;
FCrossEasy *pFCrossEasy;
FCommonDecoder *pFCommonDecoder;
#if defined (IF_CONNECT_WIFI)
#include "./FViewWEB.h"
FViewWEB *pFViewWEB;
#endif

void LoadingFsaProsesses() {
    bool bRet1=false;
    pFLightEasy_1 = new FLightEasy("FLightEasy");
    string vFSALightEasy_1 = "LightEasy_1;FLightEasy;LightEasy_1;0;0;0;0;InitFsaWorld;1;1";
    static CVarFSA varLightEasy_1(pTAppProcesses,vFSALightEasy_1);
    varLightEasy_1.pLFsaAppl = pFLightEasy_1;
    pTAppProcesses->pSetVarFSA->Add(varLightEasy_1);

    pFLightEasy_2 = new FLightEasy("FLightEasy");
    string vFSALightEasy_2 = "LightEasy_2;FLightEasy;LightEasy_2;0;0;0;0;InitFsaWorld;1;1";
    static CVarFSA varLightEasy_2(pTAppProcesses,vFSALightEasy_2);
    varLightEasy_2.pLFsaAppl = pFLightEasy_2;
    pTAppProcesses->pSetVarFSA->Add(varLightEasy_2);

    pFCrossEasy = new FCrossEasy("FCrossEasy");
    string vFSACrossEasy = "CrossEasy;FCrossEasy;CrossEasy;0;0;0;0;InitFsaWorld;1;1";
    static CVarFSA varCrossEasy(pTAppProcesses,vFSACrossEasy);
    varCrossEasy.pLFsaAppl = pFCrossEasy;
    pTAppProcesses->pSetVarFSA->Add(varCrossEasy);

#if defined (IF_CONNECT_WIFI)
    pFViewWEB = new FViewWEB("FViewWEB");
    string vFSAViewWEB = "ViewWEB;FViewWEB;ViewWEB;0;0;0;0;WEB;1;1";
    static CVarFSA varViewWEB(pTAppProcesses,vFSAViewWEB);
    varViewWEB.pLFsaAppl = pFViewWEB;
//    pTAppProcesses->pSetVarFSA->Add(varViewWEB);
#endif    
/*
    pFCommonDecoder = new FCommonDecoder("FCommonDecoder");
    string vFSACommonDecoder = "CommonDecoder;FCommonDecoder;CommonDecoder;0;0;0;0;FsaWorld2;1;1";
    static CVarFSA varCommonDecoder(pTAppProcesses,vFSACommonDecoder);
    varCommonDecoder.pLFsaAppl = pFCommonDecoder;
    pTAppProcesses->pSetVarFSA->Add(varCommonDecoder);
*/    
/*
*/
/*
    if (pFLightEasy_2->pVarStrInitColor) {
        pFLightEasy_2->pVarStrInitColor->SetDataSrc(nullptr, "Green", nullptr);
        pFLightEasy_2->pVarStrInitColor->UpdateVariable();
    }
*/
    pTAppProcesses->pSetVarFSA->CreateProcesses();
    Serial.printf("View Load Processes\n");
    CIteratorVarFSA next = pTAppProcesses->pSetVarFSA->pArray->begin();
    while (next!=pTAppProcesses->pSetVarFSA->pArray->end()) {
        CVarFSA *pV = &*next;
//        qDebug()<<"Load "<<pV->strName.c_str();
        Serial.printf("Load %s\n", pV->strName.c_str());
        next++;
    }
    Serial.printf("End View Load Processes\n");
    pFLightEasy_2->nCounter = 35;

}
