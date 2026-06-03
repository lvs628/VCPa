#include "Config.h"
#if defined(IF_DPP)
#include "FsaExampl/ClassicTasks/DPP/FDppDiningRoom.h"
FDppDiningRoom *pFDppDiningRoom;
#endif  // IF_DPP
#include <TAppProcesses.h>        

void LoadingFsaProsesses() {
#if defined(IF_DPP)
    pFDppDiningRoom = new FDppDiningRoom("FDppDiningRoom");
    string vFSARoom = "Room;FDppDiningRoom;Room;0;0;0;0;InitFsaWorld;1;1";
    static CVarFSA varRoom(pTAppProcesses,vFSARoom);
    varRoom.pLFsaAppl = pFDppDiningRoom;
    pTAppProcesses->pSetVarFSA->Add(varRoom);

#endif  // IF_DPP
    pTAppProcesses->pSetVarFSA->CreateProcesses();
    
    Serial.printf("View Load Processes\n");
    CIteratorVarFSA next = pTAppProcesses->pSetVarFSA->pArray->begin();
    while (next!=pTAppProcesses->pSetVarFSA->pArray->end()) {
        CVarFSA *pV = &*next;
        Serial.printf("Load %s\n", pV->strName.c_str());
        next++;
    }
    Serial.printf("End View Load Processes\n");
}
