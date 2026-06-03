#ifndef PHILOSOPHERMANAGER_H
#define PHILOSOPHERMANAGER_H

#include <Arduino.h>
#include "DiningTable.h"

class PhilosopherManager {
private:
    DiningTable* diningTable;
    unsigned long lastUpdateTime;
    uint8_t currentAutoStep;
    bool autoMode;
    
public:
    PhilosopherManager(DiningTable* table) : diningTable(table), lastUpdateTime(0), 
                                              currentAutoStep(1), autoMode(false) {}
    
    void update() {
        if (!autoMode) return;
        
        unsigned long currentTime = millis();
        if (currentTime - lastUpdateTime > 2000) { // Каждые 2 секунды
            lastUpdateTime = currentTime;
            
            if (currentAutoStep <= 6) {
                diningTable->executeStep(currentAutoStep);
                currentAutoStep++;
                
                if (currentAutoStep > 6) {
                    autoMode = false; // Автоматически завершаем после 6 шага
                }
            }
        }
    }
    
    void startAutoMode() {
        autoMode = true;
        currentAutoStep = 1;
        lastUpdateTime = millis();
    }
    
    void stopAutoMode() {
        autoMode = false;
    }
    
    bool isAutoMode() {
        return autoMode;
    }
    
    void manualStep(uint8_t step) {
        diningTable->executeStep(step);
    }
};

#endif