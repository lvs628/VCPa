#if !defined(SIMPLETIMER_H)
#define SIMPLETIMER_H
#include <chrono>

class SimpleTimer {
private:
    // Используем steady_clock для гарантии монотонности
    using clock = std::chrono::steady_clock;
    using time_point = std::chrono::time_point<clock>;

    time_point start_time;

public:
    // Конструктор по умолчанию
    SimpleTimer();

    // Запуск (сброс) таймера
    void start();

    // Возвращает прошедшее время в миллисекундах (qint64 -> long long)
    long long elapsed() const;

    // Возвращает прошедшее время в наносекундах
    long long nsecsElapsed() const;

    // Перезапускает таймер и возвращает время, прошедшее с предыдущего запуска (в мс)
    long long restart();
};
#endif