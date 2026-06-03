#ifndef FDPPWRITESTATES_H
#define FDPPWRITESTATES_H


#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
#include "lfsaappl.h"


extern LArc TBL_DppWriteStates[];
class FDppDiningRoom;
class FDppWriteStates :
    public LFsaAppl
{
public:
    bool FCreationOfLinksForVariables();
    FDppWriteStates(string strNam, LArc* pTBL=TBL_DppWriteStates);
    virtual ~FDppWriteStates(void);
    string strNameFile{"DPP_Phil_States"};
    FDppDiningRoom *pFDppDiningRoom{nullptr};
    int x2(), x3();
    int x12();
    void y12();
private:
    void y1(), y2(), y3();
    ofstream ifbout;
protected:
    long	lCurrentSteps{0};	//	номер текущего шага моделирования
    string strShot;
};

#endif // FDPPWRITESTATES_H
