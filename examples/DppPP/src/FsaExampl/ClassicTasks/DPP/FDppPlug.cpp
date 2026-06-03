// FDppPlug.cpp: implementation of the FDppPlug class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "FDppPlug.h"
#include "FDppPhil.h"
#include "FDppDiningRoom.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

extern LArc FDppPlugTBL[];
FDppPlug::FDppPlug(FDppPhil *pFPh)
    :LFsaAppl(FDppPlugTBL, "Plug")
{
    pFDppPhil = pFPh;
}

FDppPlug::~FDppPlug() { }
LArc FDppPlugTBL[] = {
    LArc("f",   "o",	"x4",       "--"),	//	вилка занята философом
    LArc("f",   "o",	"^x4x3",	"--"),	//	вилка занята соседом слева
    LArc("o",	"f",	"^x3",      "--"),	//	вилка свободна, ни кто не хочет есть
    LArc()
  };
//	вилка нужна(левому соседу)?
int FDppPlug::x3() { return pFDppPhil->pFDppPhil_Left->pVarIWantEat->GetDataSrc(); }
//	вилка нужна мне?
int FDppPlug::x4() { return pFDppPhil->pVarIWantEat->GetDataSrc(); }
