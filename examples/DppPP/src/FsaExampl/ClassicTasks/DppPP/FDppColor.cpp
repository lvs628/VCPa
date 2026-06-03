#include "stdafx.h"
#include "FDppColor.h"

static LArc TBL_DppColor[] = {
    LArc("st",		"st","^x12",	"y12"),			//
    LArc("st",		"wf","x7x12",	"--"),			//
    LArc("wf",		"eo","x6",      "--"),			//
    LArc("wf",		"wo","x3^x6",	"y3"),			//
    LArc("eo",		"eats","x2^x4",   "y1"),		//
    LArc("eo",		"wf","x4",      "y4"),			//
    LArc("eo",		"eo","^x2^x4",  "y5"),			//
    LArc("wo",		"wf","^x3",     "--"),			//
//    LArc("wo",		"wf","x8",     "--"),			//
    LArc("eats",	"high","--",    "y7"),			//
    LArc("high",	"wf",   "--",   "y8"),			//
/*
        LArc("st",		"st","^x12",	"y12"),			//
        LArc("st",		"wf","x7x12",	"--"),			//
        LArc("wf",		"eo","x6",      "--"),			//
        LArc("wf",		"wo","x3^x6",	"y3"),			//
        LArc("eo",		"eats","x2^x4",   "y1"),		//
        LArc("eo",		"wf","x4",      "y4"),			//
        LArc("eo",		"eo","^x2^x4",  "y5"),			//
        LArc("wo",		"ef","^x3x6",   "--"),			//
        LArc("eats",	"high","--",    "y7"),			//
        LArc("high",	"wf",   "--",   "y8"),			//
        LArc("ef",		"wf","x2^x3",   "y1y2y3"),		//
        LArc("ef",		"wf","^x2x3",   "y2y3"),		//
*/
    LArc()
};

FDppColor::FDppColor(string strNam):
    FDppPhilFork(strNam, TBL_DppColor)
{
}

FDppColor::~FDppColor(void)
{
}

bool FDppColor::FCreationOfLinksForVariables() {
    pVarMealTime = CreateLocVar("nMealTime", CLocVar::vtInteger, "meal time", true, "2000");
    pVarHighTime = CreateLocVar("nHighTime", CLocVar::vtInteger, "high time", true, "3000");
    FDppPhilFork::FCreationOfLinksForVariables();
    return true;
}

int FDppColor::x6() {
    bool b = string(pFDppPhil_Left->FGetState()) == "wf";
    if (!b) return false;
    return FDppPhilFork::x6();
}

int FDppColor::x8() {
    bool b = string(pFDppPhil_Left->FGetState()) == "high";
    return b;
}


void FDppColor::y7() {
    int n = pVarMealTime->GetDataSrc();
    n = 2000;
    n = 0;
    int nRnd = n;
    this->FCreateDelay(nRnd);
}

void FDppColor::y8() {
    int n = pVarHighTime->GetDataSrc();
//    int nRnd = QRandomGenerator::global()->bounded(n/2, n);
    n = 3000;
    n = 0;
    int nRnd = n;
    this->FCreateDelay(nRnd);
}
