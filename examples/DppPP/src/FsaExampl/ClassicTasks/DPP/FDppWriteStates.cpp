#include "stdafx.h"
#include "FDppWriteStates.h"
#include "FDppDiningRoom.h"
#include "FDppPlug.h"

LArc TBL_DppWriteStates[] = {
    LArc("st", "st", "^x12",	"y12"),	//
    LArc("st", "ws", "x12",	"--"),	//
    LArc("ws", "w0", "x3",	"y1"),	//
    LArc("w0", "w0", "x2",	"y2"),	//
    LArc("w0", "w1", "^x2",	"y2"),	//
    LArc("w1", "w2", "--",	"y3"),	//
    LArc("w2", "w2", "--",	"--"),	//
    LArc()
};
FDppWriteStates::FDppWriteStates(string strNam, LArc* pTBL):
    LFsaAppl(pTBL, strNam)
{
}

FDppWriteStates::~FDppWriteStates(void)
{
}

bool FDppWriteStates::FCreationOfLinksForVariables() {

    return true;
}

int FDppWriteStates::x2() {
    if (pFDppDiningRoom->IArrayDppPhil.size() == 0)
        return false;
    FDppPhil *currentPhilosopher;
    TIIteratorDppPhil iterPhilosopher;
    iterPhilosopher = pFDppDiningRoom->IArrayDppPhil.begin();
    bool bBr=false;
    int nMax; int nMin;
    iterPhilosopher = pFDppDiningRoom->IArrayDppPhil.begin();
    currentPhilosopher= *iterPhilosopher++;
    nMax = currentPhilosopher->GetForkNumber();
    nMin = currentPhilosopher->GetForkNumber();
    while (iterPhilosopher != pFDppDiningRoom->IArrayDppPhil.end())
    {
        currentPhilosopher= *iterPhilosopher++;
        if ((pFDppDiningRoom->bSortingOder && currentPhilosopher->GetForkNumber()>nMax)
            || (!pFDppDiningRoom->bSortingOder && currentPhilosopher->GetForkNumber()<nMin)
                ) {
            bBr = true;
            break;
        }
        nMax = currentPhilosopher->GetForkNumber();
        nMin = currentPhilosopher->GetForkNumber();
    }
//    if (iterPhilosopher == pFDppDiningRoom->VectorIDppPhil.end())
//        pFDppDiningRoom->bOkSort = true;
    return bBr;
}

int FDppWriteStates::x3() { return pFDppDiningRoom->IArrayDppPhil.size() > 0; }

int FDppWriteStates::x12() { return pFDppDiningRoom != nullptr; }

void FDppWriteStates::y1() {
//    y2();
}

void FDppWriteStates::y12() { FInit(); }

// запись в файл протокола
void FDppWriteStates::y2() {
//    Serial.print("FDppWriteStates::y2()");
    if (pFDppDiningRoom->nNumberOfPhilosophers == 0)
        return;
    char ch[20];
    string str;
    lCurrentSteps++;
    FDppPhil *currentPhilosopher;
    TIIteratorDppPhil iterPhilosopher;
    if (pFDppDiningRoom->bIfWriteArray) {
        strShot="    "; str = "";
        iterPhilosopher = pFDppDiningRoom->IArrayDppPhil.begin();
        while (iterPhilosopher != pFDppDiningRoom->IArrayDppPhil.end())
        {
            currentPhilosopher= *iterPhilosopher++;
            char buffer[4]; // достаточно для %3d + нулевой символ
            memset(buffer, 0, sizeof(buffer));
            sprintf(buffer, "%2d", currentPhilosopher->GetForkNumber());
            str += string(buffer) + ",";
        }
        strShot += str;
//        qDebug()<<lCurrentSteps<<":"<<strShot.c_str();
        Serial.printf("%d: %s\n", lCurrentSteps, strShot.c_str()); 

    }
}
// закрыть файл протокола
void FDppWriteStates::y3() {
//    qDebug()<<"pFDppDiningRoom->bOkSort!!!";
    Serial.println("pFDppDiningRoom->bOkSort!!!");
    pFDppDiningRoom->bOkSort = true;
    // Останавливаем таймер и вычисляем общее время
//    pFDppDiningRoom->pMainWindow->sortingTimeMs = pFDppDiningRoom->pMainWindow->sortTimer.elapsed();
////    appendLog("Total sorting time: " + pFDppDiningRoom->pMainWindow->formatTime(pFDppDiningRoom->pMainWindow->sortingTimeMs));
//    qDebug()<<"Total sorting time: " + pFDppDiningRoom->pMainWindow->formatTime(pFDppDiningRoom->pMainWindow->sortingTimeMs);

}

