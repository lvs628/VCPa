#include "stdafx.h"
#include "FDppPhil.h"
#include "FDppPlug.h"
#include "FDppDiningRoom.h"

LArc TBL_DppPhil[] = {
    LArc("st",  "w",    "x7",   "y12"),     //  приступаем
    LArc("w",	"e",    "^x5x6","--"),      //	"есть"=1, справа "гуляет"
    LArc("w",	"w",    "x5",   "y3"),      //	облом, правый хочет "есть"->сброс "есть"=0
    LArc("e",   "w",    "x2",   "y1y2y3"),  //	"поел", сброс номеров вилок
    LArc("e",   "w",    "^x2",  "y2y3"),    //	сброс номеров, сброс "есть"=0
    LArc()
};

FDppPhil::FDppPhil(string strNam, LArc *pTP):
    LFsaAppl(pTP, strNam)
{
}

FDppPhil::~FDppPhil(void)
{
    if (pFDppPlug) { delete pFDppPlug; pFDppPlug = nullptr; }
    if (pFDppServant) { delete pFDppServant; pFDppServant = nullptr; }
}

bool FDppPhil::FCreationOfLinksForVariables() {
    pVarForkNumber =  CreateLocVar("nForkNumber", CLocVar::vtInteger, "fork number");
    pVarIWantEat = CreateLocVar("bIWantEat", CLocVar::vtBool, "I Want Eat");
    pVarIWantEat->bSerial = true;
    pVarForkNumber =  CreateLocVar("nForkNumber", CLocVar::vtInteger, "fork number");
    if (!pFDppPlug) {
        pTNetFsa = GetPointerToNet();
        pFDppPlug = new FDppPlug(this);
        pFDppPlug->FLoad(pTNetFsa, "FPlug", 0);
        pTNetFsa->go_task();
    }
    return true;
}

void FDppPhil::SetIWahtEat(bool b) {
    pVarIWantEat->SetDataSrc(this, b);
    nAccountNotEat=0;
}
//	вилка соседа справа свободна?
int FDppPhil::x2() {
    bool b1 = string(pFDppPhil_Right->FGetState()) == "w";      // так - тест работает во всех режимах
    return b1;
};

int FDppPhil::x5() {
    bool bEat = pVarIWantEat->GetDataSrc();
    bool bRight = pFDppPhil_Right->pVarIWantEat->GetDataSrc();
    if (bEat) {
        if (bRight) return true;
        else return false;
    }
    return false;
}

int random(int num);
int FDppPhil::x6() {
    if (pFDppDiningRoom->bOkSort)
        return false;
    if (pFDppDiningRoom->IArrayDppPhil.size() == 0) return false;
//==0
    if (pFDppDiningRoom->nOperation==0) {
        if (nNumPhil == (int)pFDppDiningRoom->IArrayDppPhil.size()) {
            if (!pVarIWantEat->GetDataSrc() || pFDppPhil_Left->nNumPhil ) {
                nAccountNotEat++;
                if (nAccountNotEat==50) { SetIWahtEat(true); return true; }
                return false;
            }
            else { nAccountNotEat=0; return true; }
        }
        else {
            if (!pFDppPhil_Right->pVarIWantEat->GetDataSrc()) { SetIWahtEat(true); return true; }
            else {
                nAccountNotEat++;
                if (nAccountNotEat==50) { SetIWahtEat(true); return true; }
                return false;
            }
        }
    }
//==2
    if (pFDppDiningRoom->nOperation==2) {
        if (pFDppDiningRoom->bSortingOder) {
            int n1 = GetForkNumber();
            int n2 = pFDppPhil_Right->GetForkNumber();
            if (!pFDppPhil_Right->pVarIWantEat->GetDataSrc()) {
                if (nNumPhil==1) {
                    if(n1 < n2) { SetIWahtEat(true); return true; }
                    return false;
                }
                else {
                    if (nNumPhil==(int)pFDppDiningRoom->IArrayDppPhil.size()) {
                        if (!pFDppPhil_Right->pVarIWantEat->GetDataSrc()) {
                            if(n1 > n2) { SetIWahtEat(true); return true; }
                        }
                    }
                    else {
                        if(n1 > n2) { SetIWahtEat(true); return true; }
                    }
                    return false;
                }
                return false;
            }
            return false;
        }
        else {
            int n1 = GetForkNumber();
            int n2 = pFDppPhil_Right->GetForkNumber();
            if (!pFDppPhil_Right->pVarIWantEat->GetDataSrc()) {
                if (nNumPhil== 1) {
                    if(n1 > n2) { SetIWahtEat(true); return true; }
                    return false;
                }
                else {
                    if (nNumPhil==(int)pFDppDiningRoom->IArrayDppPhil.size()) {
                        if (!pFDppPhil_Right->pVarIWantEat->GetDataSrc()) {
                            if(n1 < n2) {
                                if (!pFDppPhil_Left->pVarIWantEat->GetDataSrc()) {
                                    SetIWahtEat(true); return true;
                                }
                                return false;
                            }
                        }
                    }
                    else {
                        if(n1 < n2) { SetIWahtEat(true); return true; }
                    }
                    return false;
                }
                return false;
            }
            return false;
        }
    }
    if (pFDppDiningRoom->nOperation==1) {
        int n = pFDppDiningRoom->nNumberOfPhilosophers;
        n = random(2*n);
        if (n == nNumPhil) { SetIWahtEat(true); return true; }
    }
    return false;
}
int FDppPhil::x7() { return nNumPhil >0; }

int FDppPhil::x12() {
    return pFDppPhil_Left && pFDppPhil_Right && pFDppDiningRoom;
}

void FDppPhil::y1() {
    nAccountNotEat = 0;
    int n1, n2;
    n1 = GetForkNumber();
    n2 = pFDppPhil_Right->GetForkNumber();
    bIfChange = false;
    if (pFDppDiningRoom->bSortingOder) {
        if (nNumPhil != 1) {
            if(n1 > n2) {
                pFDppPhil_Right->SetForkNumber(n1);
                SetForkNumber(n2);
                pFDppDiningRoom->nMovesMajordomo++;
                bIfChange = true;
            }
        }
        else {
            if(n1 < n2) {
                pFDppPhil_Right->SetForkNumber(n1);
                SetForkNumber(n2);
                pFDppDiningRoom->nMovesMajordomo++;
                bIfChange = true;
            }
        }
    }
    else {
        if (nNumPhil != 1) {
            if(n1 < n2) {
                pFDppPhil_Right->SetForkNumber(n1);
                SetForkNumber(n2);
                pFDppDiningRoom->nMovesMajordomo++;
                bIfChange = true;
            }
        }
        else {
            if(n1 > n2) {
                pFDppPhil_Right->SetForkNumber(n1);
                SetForkNumber(n2);
                pFDppDiningRoom->nMovesMajordomo++;
                bIfChange = true;
            }
        }
    }
    pVarIWantEat->SetDataSrc(this, 0.0);
}
// сбросить номер философа, взявшего вилку
void FDppPhil::y2() {
    static_cast<FDppPlug*>(pFDppPlug)->nNumPhil = 0;
    static_cast<FDppPlug*>(pFDppPhil_Right->pFDppPlug)->nNumPhil = 0;
}

void FDppPhil::y3() { pVarIWantEat->SetDataSrc(this, 0.0); }

void FDppPhil::y12() { FInit(); }

int FDppPhil::GetForkNumber() { return pVarForkNumber->GetDataSrc(); }

void FDppPhil::SetForkNumber(int n) {
    double d = n;
    pVarForkNumber->SetDataSrc(this, d);
}
