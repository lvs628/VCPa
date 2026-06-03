#ifndef FCROSSEASY_H
#define FCROSSEASY_H
#include "FCrosswalk.h"


class FCrossEasy: public FCrosswalk
{
public:
    LFsaAppl* Create(CVarFSA *pCVF) { return new FCrossEasy(nameFsa); }
    bool FCreationOfLinksForVariables();
    FCrossEasy(string strNam);
    CVar    *pVarMaxCntr;
    CVar    *pVarCntr;
    int nCounter{0};
protected:
    void y14();

};

#endif // FCROSSEASY_H
