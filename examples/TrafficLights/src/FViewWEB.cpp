#include "Config.h"
#if defined (IF_CONNECT_WIFI)
#include "stdafx.h"
#include "FViewWEB.h"
#include <WiFi.h>
#include <WebServer.h>

extern WebServer server;

LArc TBL_ViewWEB[] = {
    LArc("st",		"st","--",	"y1"),
    LArc()
};

FViewWEB::FViewWEB(string strNam, LArc *pTBL):
    LFsaAppl(pTBL, strNam, nullptr)
{
}

void FViewWEB::y1() { 
    if (WiFi.status() == WL_CONNECTED) {
        server.handleClient();
    }
}
#endif