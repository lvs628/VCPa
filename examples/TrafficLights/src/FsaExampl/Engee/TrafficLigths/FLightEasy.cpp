#include "stdafx.h"
#include "FLightEasy.h"

LArc TBL_LightEasy[] = {
    LArc("st",		"st","--",	"y14"),
    LArc()
};

FLightEasy::FLightEasy(string strNam):
    FTrafficLight(strNam, TBL_LightEasy)
{
}

bool FLightEasy::FCreationOfLinksForVariables() {
    FTrafficLight::FCreationOfLinksForVariables();
    pVarMaxCntr = CreateLocVar("max_cntr", CLocVar::vtInteger, "", true, "55");
    pVarCntr = CreateLocVar("сurrent_cntr", CLocVar::vtInteger, "");
    nCounter = 0;
    if (x1()) { nCounter = 0; }
    if (x2()) { nCounter = 50; }
    if (x3()) { nCounter = 35; }
    return true;
}

void FLightEasy::y14() {
    pVarCntr->SetDataSrc(nullptr, nCounter);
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
    int n = pVarMaxCntr->GetDataSrc();
    if (nCounter == pVarMaxCntr->GetDataSrc())
        nCounter=0;
}
