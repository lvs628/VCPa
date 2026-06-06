#include "Config.h"
#include "FLightEasy.h"

FLightEasy::FLightEasy(String strNam):
    FTrafficLight(strNam)
{
}

void FLightEasy::run() { y14(); }

void FLightEasy::y14() {
    if (nCounter == 0) { y2(); y3(); y5(); y16(); }
    else if (nCounter == 30) { y4(); }
    else if (nCounter == 35) { y1(); y3(); y6(); y15(); }
    else if (nCounter == 45) { y5(); }
    else if (nCounter == 46) { y6(); }
    else if (nCounter == 47) { y5(); }
    else if (nCounter == 48) { y6(); }
    else if (nCounter == 49) { y5(); }
    else if (nCounter == 50) { y4(); }
    nCounter++;
    int n = pVarMaxCntr;
    if (nCounter == pVarMaxCntr)
        nCounter=0;
}
