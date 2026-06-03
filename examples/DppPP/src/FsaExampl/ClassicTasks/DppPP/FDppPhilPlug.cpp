#include "stdafx.h"
#include "FDppPhilPlug.h"
#include "../DPP/FDppDiningRoom.h"
//#include <QRandomGenerator>

LArc TBL_DppPhilPlug[] = {
    LArc("st",		"st","^x12",	"y12"),			//
    LArc("st",		"wf","x7x12",	"--"),			//
    LArc("wf",		"eo","x6",      "--"),			//
    LArc("wf",		"wo","x3^x6",	"y3"),			//
    LArc("eo",		"wf","x2^x4",   "y1"),			//
    LArc("eo",		"wf","x4",      "y4"),			//
    LArc("eo",		"eo","^x2^x4",  "y5"),			//
    LArc("wo",		"wf","^x3",     "--"),			//
    LArc()
};

FDppPhilFork::FDppPhilFork(string strNam, LArc* pTBL):
    FDppPhil(strNam, pTBL)
{
}

FDppPhilFork::~FDppPhilFork(void)
{
}

bool FDppPhilFork::FCreationOfLinksForVariables() {
    FDppPhil::FCreationOfLinksForVariables();
    pVarIWantEat = CreateLocVar("bIWantEat", CLocVar::vtBool, "I Want Eat");
//    pVarIWantEat->bSerial = true;
    nNumPhil = 0;
    SetForkNumber(0);
    return true;
}

void FDppPhilFork::SetIWahtEat(bool b) {
    pVarIWantEat->SetDataSrc(this, b);
}
//	к вилке соседа справа разрешен доступ?
int FDppPhilFork::x2() {
    bool b_wo = string(pFDppPhil_Right->FGetState()) == "wo";      // так - тест работает во всех режимах
    if (!b_wo) {
        if (nAccountNotEat>=nMaxAccount) {
            SetIWahtEat(false);
            return true;
        }
    }
    return b_wo;
};
//	левый сосед "ест"?
int FDppPhilFork::x3() {
    bool b = string(pFDppPhil_Left->FGetState()) == "eo";
    return b;
};
// превышен счетчик ожидания
int FDppPhilFork::x4() {
    if (nAccountNotEat>=nMaxAccount) {
        return true;
    }
    return false;
}
// разрешено "есть"?
int random(int num);
int FDppPhilFork::x6() {
    SetIWahtEat(false);
    if (pFDppDiningRoom->bOkSort)
        return false;
    if (pFDppDiningRoom->IArrayDppPhil.size() == 0) return false;
//==0
    if (pFDppDiningRoom->nOperation==0) {
        if (!pFDppPhil_Right->pVarIWantEat->GetDataSrc()) { SetIWahtEat(true); return true; }
        else return false;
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
//==1
    if (pFDppDiningRoom->nOperation==1) {
        int n = pFDppDiningRoom->nNumberOfPhilosophers;
        n = pFDppDiningRoom->nNumberOfPhilosophers+1;
        if (n == nNumPhil) { SetIWahtEat(true); return true; }
    }
    return false;
}
// процесс "еды" (сортировка вилок)
void FDppPhilFork::y1() {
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
// сброс разрешения "есть"
void FDppPhilFork::y3() {
    pVarIWantEat->SetDataSrc(this, 0.0);
}
//
void FDppPhilFork::y4() {
    if (nAccountNotEat>0) {
    }
    else {
    }
    if (nAccountNotEat>=nMaxAccount) {
        nAccountNotEat = 0;
//        int n = random(30);
        int n = pFDppDiningRoom->nNumberOfPhilosophers*2;
        if (n >= pFDppDiningRoom->nNumberOfPhilosophers) {
            nMaxAccount = n;
        }
    }
}
//
void FDppPhilFork::y5() {
    nAccountNotEat++;
}
