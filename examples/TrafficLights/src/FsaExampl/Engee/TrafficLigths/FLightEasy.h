#ifndef FLIGHTEASY_H
#define FLIGHTEASY_H
#include "FTrafficLight.h"

class FLightEasy: public FTrafficLight
{
public:
    LFsaAppl* Create(CVarFSA *pCVF) { return new FLightEasy(nameFsa); }
    bool FCreationOfLinksForVariables();
    FLightEasy(string strNam);
    CVar    *pVarMaxCntr;
    CVar    *pVarCntr;
    int nCounter{0};
protected:
    void y14();
};

#endif // FLIGHTEASY_H
