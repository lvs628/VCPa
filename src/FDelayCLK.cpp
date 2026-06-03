// FDelayCLK.cpp: implementation of the FDelayCLK class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "FDelayCLK.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

// резализует задержку на заданное число (n > 0) тактов
// возвращает текущее значение счетчика задержки тактов (по нарастанию значения).
// завершает работу, если значение счеткика задержанных тактов равно число 
// тактов, на которое нужно организовать задержку 
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
extern LArc TT_DelayCLK[];

FDelayCLK::FDelayCLK(long lD, long *plD)
    :LFsaAppl(TT_DelayCLK, "LSYSLB:FDelayCLK")
{
	plDelay = plD;
	lCurrent = 0;
	lDelay = 0;
	if (lD>0) 
		lDelay = lD-1;
	else lDelay = 0;
}

FDelayCLK::~FDelayCLK() { }

LArc TT_DelayCLK[] = {
    LArc("ss","00", "--", 	"y2"),
//	LArc("QQ","Q1", "--", 	"--"),
//	LArc("Q1","Q1", "^x1", 	"y1"),
//	LArc("Q1","00", "x1", 	"y2"),

//	LArc("D","D", "^x1", 	"y1"),
//	LArc("D","00", "x1", 	"y2"),
	LArc("Dd","Dd1", "^x1x2", 	"y1"),
	LArc("Dd","00", "x1x2", 	"y2"),
	LArc("Dd1","Dd", "^x1x2", 	"y1"),
	LArc("Dd1","00", "x1x2", 	"y2"),
//	LArc("Dd2","00", "x2x3", 	"--"),
	LArc()
  };

int FDelayCLK::x1(){ 
//	return true; 
	if (!lDelay) return true;
	return lCurrent>=lDelay; 
}

int FDelayCLK::x2(){ 
	return true; 
}

int FDelayCLK::x3(){ 
	return true; 
}

void FDelayCLK::y1() { 

	lCurrent++;
	if (plDelay) { *plDelay = lCurrent;	}
}

void FDelayCLK::y2() { 
	lCurrent=0;
	if (plDelay) { *plDelay = lCurrent;	}
}

long FDelayCLK::GetDelay() { return lDelay; }

void FDelayCLK::SetDelay(long lD, long *plD) { 
	lDelay = lD; 
	lCurrent=0;
	plDelay = plD;
}

void FDelayCLK::Add(long lD) {	lDelay +=lD; }

void FDelayCLK::Sub(long lD)
{
	if (lDelay>0) lDelay -=lD;
	else lDelay=0;
	if (lDelay<0) lDelay=0;
}
