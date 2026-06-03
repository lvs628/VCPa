#ifndef FDppPhilFork_H
#define FDppPhilFork_H


#include "stdafx.h"
#include "lfsaappl.h"
#include "../DPP/FDppPhil.h"


extern LArc TBL_DppPhilPlug[];
class FDppDiningRoom;
class FDppPhilFork :
    public FDppPhil
{
public:
    void SetIWahtEat(bool b);
    bool FCreationOfLinksForVariables();
    FDppPhilFork(string strNam, LArc* pTBL = TBL_DppPhilPlug);
    virtual ~FDppPhilFork(void);

    int x6();
protected:
    int x2();	//
    int x3();	//
    int x4();	//
    void y1();
    void y3();
    void y4();
    void y5();
};

#endif // FDppPhilFork_H
