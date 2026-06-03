#include "stdafx.h"
#include "FCrossEasy.h"

LArc TBL_CrossEasy[] = {
    LArc("st",		"st","--",	"y14"),
    LArc()
};

FCrossEasy::FCrossEasy(string strNam):
    FCrosswalk(strNam, TBL_CrossEasy)
{
}

bool FCrossEasy::FCreationOfLinksForVariables() {
    FCrosswalk::FCreationOfLinksForVariables();
    pVarMaxCntr = CreateLocVar("max_cntr", CLocVar::vtInteger, "", true, "55");
    pVarCntr = CreateLocVar("сurrent_cntr", CLocVar::vtInteger, "");
    nCounter = 0;
    return true;
}

void FCrossEasy::y14() {
    pVarCntr->SetDataSrc(nullptr, nCounter);
    if (nCounter == 0 ) { 
//        if (TimeMs>0)
//            Serial.printf("\nnCounter=%d", nCounter);
        y2(); y3(); y8(); 
    }
    else if (nCounter == 20) { y1(); y4(); }
    else if (nCounter == 30) { y2(); y3(); }
    nCounter++;
    if (nCounter == pVarMaxCntr->GetDataSrc()) nCounter=0;
}
