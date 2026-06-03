#ifndef WEBLIGHTSSTATE_H
#define WEBLIGHTSSTATE_H
// Переменные для веб-интерфейса
struct WebLightsState {
    bool car1_red = false;
    bool car1_yellow = false;
    bool car1_green = false;
    bool car1_blinking = false;
    
    bool car2_red = false;
    bool car2_yellow = false;
    bool car2_green = false;
    bool car2_blinking = false;
    
    bool ped_red = false;
    bool ped_green = false;
    bool ped_blinking = false;
};
#endif