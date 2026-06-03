#ifndef DININGTABLE_H
#define DININGTABLE_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include "Philosopher.h"

class DiningTable {
private:
    static const uint8_t NUM_PHILOSOPHERS = 5;
    Philosopher* philosophers[NUM_PHILOSOPHERS];
    uint8_t currentStep;
    bool isSorted;
    
public:
    DiningTable() : currentStep(0), isSorted(false) {
        for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
            philosophers[i] = new Philosopher(i + 1);
        }
    }
    
    ~DiningTable() {
        for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
            delete philosophers[i];
        }
    }
    
    void initialize() {
        for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
            philosophers[i]->setState(ST);
        }
        currentStep = 0;
        isSorted = false;
    }
    
    void executeStep(uint8_t step) {
        if (step > 6 || step < 1) return;
        
        currentStep = step;
        
        // Реализация протокола
        switch(step) {
            case 1:
                for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
                    philosophers[i]->setState(ST);
                }
                break;
                
            case 2:
                for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
                    philosophers[i]->setState(WF);
                }
                break;
                
            case 3:
                philosophers[0]->setState(WF);  // Phil_1
                philosophers[1]->setState(WF);  // Phil_2
                philosophers[2]->setState(EO);  // Phil_3
                philosophers[3]->setState(WF);  // Phil_4
                philosophers[4]->setState(WF);  // Phil_5
                break;
                
            case 4:
                philosophers[0]->setState(WF);  // Phil_1
                philosophers[1]->setState(WO);  // Phil_2
                philosophers[2]->setState(EO);  // Phil_3
                philosophers[3]->setState(WF);  // Phil_4
                philosophers[4]->setState(WF);  // Phil_5
                break;
                
            case 5:
                philosophers[0]->setState(WF);  // Phil_1
                philosophers[1]->setState(WO);  // Phil_2
                philosophers[2]->setState(EATS); // Phil_3
                philosophers[3]->setState(WF);  // Phil_4
                philosophers[4]->setState(WF);  // Phil_5
                break;
                
            case 6:
                philosophers[0]->setState(WF);  // Phil_1
                philosophers[1]->setState(WF);  // Phil_2
                philosophers[2]->setState(HIGHT); // Phil_3 - исправлено HIGHT на HIGH
                philosophers[3]->setState(WF);  // Phil_4
                philosophers[4]->setState(WF);  // Phil_5
                isSorted = true;
                break;
        }
    }
    
    String getStatusJson() const {
        StaticJsonDocument<200> doc;
        doc["currentStep"] = currentStep;
        doc["stepCounter"] = currentStep;
        doc["isSorted"] = isSorted;
        
        String json;
        serializeJson(doc, json);
        return json;
    }
    
    String getPhilosophersJson() const {
        StaticJsonDocument<1024> doc;
        JsonArray array = doc.to<JsonArray>();
        
        for(int i = 0; i < NUM_PHILOSOPHERS; i++) {
            JsonObject obj = array.createNestedObject();
            obj["id"] = i + 1;
            
            // Получаем состояние напрямую от философа
            String stateStr = "st";
            switch(philosophers[i]->getState()) {
                case ST: stateStr = "st"; break;
                case WF: stateStr = "wf"; break;
                case HIGHT: stateStr = "high"; break;
                case EATS: stateStr = "eats"; break;
                case EO: stateStr = "eo"; break;
                case WO: stateStr = "wo"; break;
            }
            obj["state"] = stateStr;
            obj["name"] = "Phil_" + String(i + 1);
        }
        
        String json;
        serializeJson(doc, json);
        return json;
    }
    
    bool getSortStatus() const { return isSorted; }
    uint8_t getCurrentStep() const { return currentStep; }
    
    Philosopher* getPhilosopher(uint8_t id) {
        if (id >= 1 && id <= NUM_PHILOSOPHERS) {
            return philosophers[id - 1];
        }
        return nullptr;
    }
    // Новый метод для установки состояния конкретного философа
    void setPhilosopherState(uint8_t id, PhilosopherState state) {
        if (id >= 1 && id <= NUM_PHILOSOPHERS) {
            philosophers[id - 1]->setState(state);
        }
    }
    
    // Новый метод для установки флага сортировки
    void setSortStatus(bool sorted) {
        isSorted = sorted;
    }
};

#endif