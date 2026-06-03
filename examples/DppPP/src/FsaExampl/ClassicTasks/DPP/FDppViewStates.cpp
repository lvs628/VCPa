#include "stdafx.h"
#include "FDppViewStates.h"
#include "FDppWriteStates.h"
#include "FDppPhil.h"
#include "FDppDiningRoom.h"
#include "SetVarFSA.h"

//*
static LArc TBL_DppViewStates[] = {
    LArc("st",		"st","^x12",	"y12"),			//
    LArc("st",		"w0","x3x12",	"--"),			//
    LArc("w0", "w0", "x2",	"y2"),	//
//    LArc("w0", "w1", "^x2x3",	"y2"),	//
    LArc("w0", "w1", "^x2",	"y2"),	//
    LArc("w1", "w1", "--",	"--"),	//
    LArc()
};
//*/
FDppViewStates::FDppViewStates(string strNam):
    FDppWriteStates(strNam, TBL_DppViewStates)
{
}

FDppViewStates::~FDppViewStates(void)
{
}

bool FDppViewStates::FCreationOfLinksForVariables() {
    pVarbClearView = CreateLocVar("bClearView", CLocVar::vtBool, "clear view");;
    pVarStrNameRoom = CreateLocVar("strNameRoom", CLocVar::vtString, "Name Room");;
    pFDppDiningRoom = static_cast<FDppDiningRoom*>(pTAppCore->pSetVarFSA->GetAddressFsa(pVarStrNameRoom->strGetDataSrc()));
    bClearView = pVarbClearView->GetDataSrc();
    if (bClearView) {
    }
    strShot = ""; savStr = "";
    return true;
}

int FDppViewStates::x1() { return FDppWriteStates::x1(); }

int FDppViewStates::x3() {
    return pFDppDiningRoom->nMovesMajordomo;
}

int FDppViewStates::x12() { return FDppWriteStates::x12(); }

void FDppViewStates::y1() { }

void FDppViewStates::y2() {
    String str="";
    lCurrentSteps++;
    strShot="";
    TIIteratorDppPhil iterPhilosopher = pFDppDiningRoom->IArrayDppPhil.begin();

    FDppPhil *currentPhilosopher;
    while (iterPhilosopher != pFDppDiningRoom->IArrayDppPhil.end())
    {
        currentPhilosopher= *iterPhilosopher++;
//        QString qstr = QString::asprintf("%3d", currentPhilosopher->nNumPlate);
//        str += qstr.toStdString() + ",";

        char buffer[4]; // достаточно для %3d + нулевой символ
        sprintf(buffer, "%3d", currentPhilosopher->GetForkNumber());
        str += String(buffer) + ",";        

    }
//    QString qstrNmov = QString::asprintf("%3d", pFDppDiningRoom->nMovesMajordomo);
//    str += "moves=" + qstrNmov.toStdString() + ",";
//    qstrStr = str.c_str();
    String qstrNmov;
    char buffer[4]; // достаточно для %3d + нулевой символ
    sprintf(buffer, "%3d", pFDppDiningRoom->nMovesMajordomo);
    qstrNmov = String(buffer);        
//    String qstrNmov = QString::asprintf("%3d", pFDppDiningRoom->nMovesMajordomo);
    str += "moves=";
    str += qstrNmov.c_str();
    str += ",";
    qstrStr = str.c_str();

}

void FDppViewStates::y12() { FDppWriteStates::y12(); }
