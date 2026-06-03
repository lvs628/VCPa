#ifndef PHILADAPTER_H
#define PHILADAPTER_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include "DiningTable.h"
#include "./FsaExampl/ClassicTasks/DPP/FDppDiningRoom.h"
#include "./FsaExampl/ClassicTasks/DPP/FDppPhil.h"
/*
// Предполагаемая структура из вашего кода
class FDppPhil {
public:
    String FGetNameProcess();
    String FGetState();
    // ... другие методы
};

class FDppDiningRoom {
public:
    std::vector<FDppPhil*> IArrayDppPhil;
    bool bOkSort;
    // ... другие методы
};
*/
class PhilAdapter {
private:
    DiningTable* webTable;
    FDppDiningRoom* cppDiningRoom;
    
    // Преобразование состояний из вашего кода в наши состояния
    PhilosopherState convertState(String cppState) {
        if (cppState == "st") return ST;
        if (cppState == "wf") return WF;
        if (cppState == "high") return HIGHT;
        if (cppState == "eats") return EATS;
        if (cppState == "eo") return EO;
        if (cppState == "wo") return WO;
        return ST; // по умолчанию
    }
    
    // Получение ID философа из имени
    uint8_t getPhilIdFromName(String name) {
        if (name.startsWith("Phil_")) {
            String idStr = name.substring(5);
            return idStr.toInt();
        }
        return 0;
    }
    
public:
    PhilAdapter(DiningTable* table, FDppDiningRoom* diningRoom) 
        : webTable(table), cppDiningRoom(diningRoom) {}
    
    // Синхронизация состояний из C++ кода в веб-таблицу
    void syncFromCpp() {
        if (!cppDiningRoom || !cppDiningRoom->IArrayDppPhil.size()) return;
        
        for (auto* phil : cppDiningRoom->IArrayDppPhil) {
            String name = phil->FGetNameProcess().c_str();
            String state = phil->FGetState().c_str();
            
            uint8_t id = getPhilIdFromName(name);
            if (id >= 1 && id <= 5) {
                PhilosopherState webState = convertState(state);
                Philosopher* webPhil = webTable->getPhilosopher(id);
                if (webPhil) {
                    webPhil->setState(webState);
                }
            }
        }
        
        // Обновляем флаг сортировки
        webTable->setSortStatus(cppDiningRoom->bOkSort);
    }
    
    // Получение JSON для веб-интерфейса (уже синхронизированный)
    String getSyncedPhilosophersJson() {
        syncFromCpp();
        return webTable->getPhilosophersJson();
    }
    
    String getSyncedStatusJson() {
        syncFromCpp();
        return webTable->getStatusJson();
    }
};

#endif
