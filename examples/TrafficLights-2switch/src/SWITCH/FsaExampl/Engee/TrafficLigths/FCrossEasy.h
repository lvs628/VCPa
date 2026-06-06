#ifndef FCROSSEASY_H
#define FCROSSEASY_H
#include "FCrosswalk.h"


class FCrossEasy: public FCrosswalk
{
public:
    FCrossEasy(String strNam);
    void run();
    int    pVarMaxCntr;
    int    pVarCntr;
    int nCounter{0};
protected:
    void y14();

};

#endif // FCROSSEASY_H
