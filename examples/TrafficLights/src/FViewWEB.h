#include "Config.h"
#if defined (IF_CONNECT_WIFI)
#ifndef FVIEWWEB_H
#define FVIEWWEB_H

#include "lfsaappl.h"

extern LArc TBL_ViewWEB[];
class FViewWEB :
    public LFsaAppl
{
public:
    FViewWEB(string strNam, LArc *pTBL=TBL_ViewWEB);
    virtual ~FViewWEB(void) {}
protected:
    void y1();
};

#endif // FVIEWWEB_H
#endif
