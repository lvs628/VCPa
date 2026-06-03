#ifndef FDPPPLUG_H
#define FDPPPLUG_H


#include <lfsaappl.h>

class FDppPhil;
class FDppPlug : public LFsaAppl
{
public:

    FDppPlug(FDppPhil *pFPh);
    virtual ~FDppPlug();
    int nNumPhil{0};   // номер философа занявшего вилку (0 - вилка свободна)
protected:
    FDppPhil	*pFDppPhil;
    int x4();	//	вилка нужна(прав)?
    int x3();	//	вилки свободны(лев)?
};


#endif // FDPPPLUG_H
