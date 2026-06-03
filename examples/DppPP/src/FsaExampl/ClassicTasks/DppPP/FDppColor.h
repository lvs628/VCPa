#ifndef FDPPCOLOR_H
#define FDPPCOLOR_H


#include "lfsaappl.h"
#include "FDppPhilPlug.h"

class FDppColor :
    public FDppPhilFork
{
public:
    bool FCreationOfLinksForVariables();
    FDppColor(string strNam);
    virtual ~FDppColor(void);
    CVar    *pVarMealTime{nullptr};         // время еды
    CVar    *pVarHighTime{nullptr};         // время кайфа (отдых после еды)
protected:
    int x6();
    int x8();
    void y7(); void y8();
};

#endif // FDPPCOLOR_H
