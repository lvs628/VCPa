#include "stdafx.h"
#include "FDppDiningRoom.h"
#include "FDppPhil.h"
#include "LConvStr.h"
#include "FDppWriteStates.h"
#include "../DppPP/FDppPhilPlug.h"
#include "../DppPP/FDppColor.h"

static LArc TBL_DppDiningRoom[] = {
    LArc("st",		"st","^x12","y12"),			//
    LArc("st",		"s1","x12",	"y12"),			//
    LArc("s1",		"s2","--",	"y1"),			//
    LArc("s2",		"s2","x1",	"y2"),			//
    LArc()
};

FDppDiningRoom::FDppDiningRoom(string strNam):
    LFsaAppl(TBL_DppDiningRoom, strNam, nullptr)
{
    nNumberOfPhilosophers = 0;
    nMovesMajordomo = 0;
//	разрешает/запрещает протоколировать внутренние состояния моделей
    bIfWriteStates = false;
    bIfWriteStates = true;
//	разрешает/запрещает протоколировать массив данных
    bIfWriteArray = true;
}

FDppDiningRoom::~FDppDiningRoom(void)
{
    if (pFDppWriteStates) { delete pFDppWriteStates; pFDppWriteStates = nullptr; }
}

bool FDppDiningRoom::FCreationOfLinksForVariables() {
    pVarOp = CreateLocVar("nOp", CLocVar::vtInteger, "");
    pVarOp->SetDataSrc(this, 2);
    pVarOp->UpdateVariable();
    nOperation = pVarOp->GetDataSrc();

    string str;
//    cstrConfBricks = "1,5,4,15,66,";
    cstrConfBricks = "1,6,15,4,5,2,7,3,9,14,10,11,8,13,12,";
    IArrayDppPhil.clear();
    vintVectorOfBricks.clear();
    if (pFDppWriteStates) { delete pFDppWriteStates; pFDppWriteStates = nullptr; }
    bOkSort = false;
    nMovesMajordomo = 0;
    bSortingOder = true;
//    bSortingOder = false;
    return true;
}

int FDppDiningRoom::x1() { return true; }

int FDppDiningRoom::x12() { return true; }

void FDppDiningRoom::y1() {
    // Запускаем таймер перед началом сортировки

    char ch[10];
    string str;
    string Str;
//    Str = cstrConfBricks.toStdString();
    Str = cstrConfBricks.c_str();
    LConvStr Cmnd;
    Cmnd = Str;
    Cmnd.SetSeparator(",");
    string strNamePhil;

    nNumberOfPhilosophers = 0;
    while (!Cmnd) {
        vintVectorOfBricks.insert(vintVectorOfBricks.begin()+nNumberOfPhilosophers, Cmnd);
        nNumberOfPhilosophers++;
    }
// создать массив философов
    bool bRet{0};
    FDppPhil    *pFDppPhil{nullptr};
    for (int i=1; i<=nNumberOfPhilosophers; i++) {
        // создать философа и сохранить в массиве ссылку на него
        itoa(i, ch,10);
        str += "Phil_" + string(ch);
//        pFDppPhil = new FDppPhil(str);
//        pFDppPhil = new FDppPhilFork(str);
        pFDppPhil = new FDppColor(str);
        pFDppPhil->pFDppDiningRoom = this;
        bRet = pFDppPhil->FLoad(pTNetFsa, str, 0);
        pFDppPhil->FInit();
//        pFDppPhil->nNumPlate = vintVectorOfBricks[i-1];
        pFDppPhil->nNumPhil = i;
        pFDppPhil->SetForkNumber(vintVectorOfBricks[i-1]);
//        if (bRet) qDebug()<<"Load"<<str.c_str();
        if (bRet) {
            string sss = "Load " + str;
            Serial.println(sss.c_str());
        }

        IArrayDppPhil.push_back(pFDppPhil);
        str="";
    }
    pTNetFsa->go_task();
    pFDppPhil_First = IArrayDppPhil[0];

    FDppPhil    *pFDppPhil_L{nullptr};
    FDppPhil    *pFDppPhil_R{nullptr};
    for (int i=0; i<nNumberOfPhilosophers; i++) {
        pFDppPhil = IArrayDppPhil[i];
        if (i==0) {
            pFDppPhil_L = IArrayDppPhil[i+1];
            pFDppPhil_R = IArrayDppPhil[nNumberOfPhilosophers-1];
        }
        else if (i==nNumberOfPhilosophers-1) {
            pFDppPhil = IArrayDppPhil[i];
            pFDppPhil_L = IArrayDppPhil[0];
            pFDppPhil_R = IArrayDppPhil[i-1];
        }
        else {
            pFDppPhil_L = IArrayDppPhil[i+1];
            pFDppPhil_R = IArrayDppPhil[i-1];
        }
        pFDppPhil->pFDppPhil_Left = pFDppPhil_L;
        pFDppPhil->pFDppPhil_Right = pFDppPhil_R;
    }
    for (int i=0; i<nNumberOfPhilosophers; i++) {
        pFDppPhil = IArrayDppPhil[i];
    }
    pFDppWriteStates = new FDppWriteStates("");
    pFDppWriteStates->pFDppDiningRoom = this;
    pFDppWriteStates->FLoad(pTNetFsa, "FDppWriteStates", 2);

    pTNetFsa->go_task();
}

void FDppDiningRoom::y2() { }

void FDppDiningRoom::y12() { FInit(); }

