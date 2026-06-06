#include "Config.h"
#include "FCrossEasy.h"

FCrossEasy::FCrossEasy(String strNam): FCrosswalk(strNam)
{
}

void FCrossEasy::run() { y14(); }

void FCrossEasy::y14() {
    pVarCntr = nCounter;
    if (nCounter == 0) { y2(); y3(); y8(); }
    else if (nCounter == 20) { y1(); y4(); }
    else if (nCounter == 30) { y2(); y3(); }
    nCounter++;
    if (nCounter == pVarMaxCntr) nCounter=0;
}
