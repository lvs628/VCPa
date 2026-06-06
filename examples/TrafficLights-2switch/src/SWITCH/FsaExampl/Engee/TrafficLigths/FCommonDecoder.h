#ifndef FCOMMONDECODER_H
#define FCOMMONDECODER_H


#include <LFsaAppl.h>

class FCommonDecoder :
    public LFsaAppl
{
public:
    FCommonDecoder(String strNam);
    virtual ~FCommonDecoder(void);
    bool *pVarStrNameRed_1;
    bool *pVarStrNameYellow_1;
    bool *pVarStrNameGreen_1;
    bool *pVarStrNameRed_2;
    bool *pVarStrNameYellow_2;
    bool *pVarStrNameGreen_2;
    int pVarCode;
    bool *pVarRed_1;
    bool *pVarYellow_1;
    bool *pVarGreen_1;
    bool *pVarRed_2;
    bool *pVarYellow_2;
    bool *pVarGreen_2;
protected:
    int x1(); int x2(); int x3(); int x4(); int x5(); int x6(); int x12();
    void y1();
};

#endif // FCOMMONDECODER_H
