#include "SimpleTimer.h"
#include <chrono>

SimpleTimer::SimpleTimer() : start_time(clock::now()) {}

// Запуск (сброс) таймера
void SimpleTimer::start() { start_time = clock::now(); }
// Возвращает прошедшее время в миллисекундах (qint64 -> long long)
long long SimpleTimer::elapsed() const {
    auto end_time = clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
}
// Возвращает прошедшее время в наносекундах
long long SimpleTimer::nsecsElapsed() const {
    auto end_time = clock::now();
    return std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count();
}
// Перезапускает таймер и возвращает время, прошедшее с предыдущего запуска (в мс)
long long SimpleTimer::restart() {
    auto now = clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(now - start_time).count();
    start_time = now;
    return duration;
}
