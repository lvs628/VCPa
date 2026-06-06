#include "Config.h"
#include "FCommonDecoder.h"
#include "FLightEasy.h"
#include "FTrafficLight.h"

extern FLightEasy *pFLightEasy_1;
extern FLightEasy *pFLightEasy_2;

FCommonDecoder::FCommonDecoder(String strNam):
    LFsaAppl(strNam)
{
}

FCommonDecoder::~FCommonDecoder(void)
{
}

#include "FLightEasy.h"
#include "FCrossEasy.h"
#include "FCommonDecoder.h"

int FCommonDecoder::x1() { return *pVarRed_1; }
int FCommonDecoder::x2() { return *pVarYellow_1; }
int FCommonDecoder::x3() { return *pVarGreen_1; }
int FCommonDecoder::x4() { return *pVarRed_2; }
int FCommonDecoder::x5() { return *pVarYellow_2; }
int FCommonDecoder::x6() { return *pVarGreen_2; }

int FCommonDecoder::x12() { return pVarRed_1!=nullptr && pVarYellow_1 && pVarGreen_1
            && pVarRed_2 && pVarYellow_2 && pVarGreen_2; }

static int nCodeSav{-1};
void FCommonDecoder::y1() {
    bool bR_1 = *pVarRed_1;
    bool bY_1 = *pVarYellow_1;
    bool bG_1 = *pVarGreen_1;
    bool bR_2 = *pVarRed_2;
    bool bY_2 = *pVarYellow_2;
    bool bG_2 = *pVarGreen_2;
    if (!bR_1&&!bY_1&&!bG_1&&bR_2&&!bY_2&&!bG_2)        { pVarCode = 8.0; }
    else if (!bR_1&&!bY_1&&bG_1&&bR_2&&!bY_2&&!bG_2)    { pVarCode = 12.0; }
    else if (!bR_1&&bY_1&&!bG_1&&bR_2&&bY_2&&!bG_2)     { pVarCode = 22.0; }
    else if (bR_1&&!bY_1&&!bG_1&&!bR_2&&!bY_2&&!bG_2)   { pVarCode = 32.0; }
    else if (bR_1&&!bY_1&&!bG_1&&!bR_2&&!bY_2&&bG_2)    { pVarCode = 33.0; }
    else if (bR_1&&!bY_1&&!bG_1&&bR_2&&!bY_2&&!bG_2)    { pVarCode = 36.0; }
    else if (bR_1&&bY_1&&!bG_1&&bR_2&&!bY_2&&!bG_2)     { pVarCode = 52.0; }
    else if (bR_1&&!bY_1&&!bG_1&&!bR_2&&bY_2&&!bG_2)    { pVarCode = 34.0; }
    int n = pVarCode;
    if (nCodeSav != n) {
        nCodeSav = n;
        Serial.printf("%s:code=%d\n", StrName, n);
    }
}
