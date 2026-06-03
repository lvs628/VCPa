#ifndef FDPPVIEWSTATES_H
#define FDPPVIEWSTATES_H


#include "FDppWriteStates.h"

class FDppViewStates :
    public FDppWriteStates
{
public:
    bool FCreationOfLinksForVariables();
    FDppViewStates(string strNam);
    virtual ~FDppViewStates(void);
    CVar *pVarStrNameRoom{nullptr};             // имя комнаты
    CVar *pVarbClearView{nullptr};

    bool bClearView{true};
protected:
    int x1();
    int x3();
    int x12();
    void y1(); void y2(); void y12();

    String qstrStr;
    String savStr;
};

#endif // FDPPVIEWSTATES_H
