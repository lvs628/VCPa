#ifndef FLIGHTEASY_H
#define FLIGHTEASY_H
#include "FTrafficLight.h"

class FLightEasy: public FTrafficLight
{
public:
    FLightEasy(String strNam);
    void run();
    int pVarMaxCntr;
    int nCounter{0};
protected:
    void y14();
};

#endif // FLIGHTEASY_H
