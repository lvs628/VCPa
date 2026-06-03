#ifndef PHILOSOPHER_H
#define PHILOSOPHER_H

#include <Arduino.h>
#include <ArduinoJson.h>

// Состояния философов
enum PhilosopherState {
    ST,     // Начальное состояние
    WF,     // Ждет (waiting)
    HIGHT,   // Сыт
    EATS,   // Ест
    EO,     // Error/Other
    WO      // Wait other
};

class Philosopher {
private:
    uint8_t id;
    PhilosopherState state;
    String stateStr;
    
public:
    Philosopher(uint8_t id) : id(id), state(ST) {
        stateStr = "st";
    }
    
    void setState(PhilosopherState newState) {
        state = newState;
        
        // Update string representation
        switch(state) {
            case ST: stateStr = "st"; break;
            case WF: stateStr = "wf"; break;
            case HIGHT: stateStr = "high"; break;
            case EATS: stateStr = "eats"; break;
            case EO: stateStr = "eo"; break;
            case WO: stateStr = "wo"; break;
            default: stateStr = "unknown";
        }
    }
    
    PhilosopherState getState() const {
        return state;
    }
    
    String getStateString() const {
        return stateStr;
    }
    
    String toJson() const {
        StaticJsonDocument<200> doc;
        doc["id"] = id;
        doc["state"] = stateStr;
        doc["name"] = "Phil_" + String(id);
        
        String json;
        serializeJson(doc, json);
        return json;
    }
};

#endif