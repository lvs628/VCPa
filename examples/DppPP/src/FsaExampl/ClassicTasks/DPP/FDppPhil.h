#ifndef FDPPPHIL_H
#define FDPPPHIL_H

#include "stdafx.h"
#include "lfsaappl.h"

extern LArc TBL_DppPhil[];
class FDppDiningRoom;
class FDppPhil :
    public LFsaAppl
{
public:
    int GetForkNumber();
    void SetForkNumber(int n);
    void SetIWahtEat(bool b);
    bool FCreationOfLinksForVariables();
    FDppPhil(string strNam, LArc *pTP = TBL_DppPhil);
    virtual ~FDppPhil(void);
    CVar        *pVarIWantEat{nullptr};         // флаг "хочу есть"
    CVar        *pVarForkNumber{nullptr};       // вилка философа (номер)
    FDppPhil    *pFDppPhil_Right{nullptr};      //	философ справа (на взгляд сидящего)
    FDppPhil	*pFDppPhil_Left{nullptr};       //	философ слева
    FDppDiningRoom  *pFDppDiningRoom{nullptr};  // комната философов

    LFsaAppl	*pFDppServant{nullptr};
    LFsaAppl	*pFDppPlug{nullptr};

    int nNumPhil;	//	номер философа

    int bIfChange{false};                       //  флаг перемещения данных
    int nMaxAccount{30};                        //  максим. число тактов ожидания
    int nAccountNotEat{0};
    int x6();
protected:
    int x2();	//	вилка соседа свободна?
    int x5();	//	вилка соседа свободна?
    int x7();	//	вилка соседа свободна?
    int x12();
    void y1(); void y2(); void y3(); void y12();
    TNetFsa *pTNetFsa{nullptr};
};
typedef vector<FDppPhil*> TIArrayDppPhil;
typedef vector<FDppPhil*>::iterator TIIteratorDppPhil;


#endif // FDPPPHIL_H
