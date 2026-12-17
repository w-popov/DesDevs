#pragma once

#include "Arduino.h"

namespace hw1
{
    /**
     * Входы
     */
    constexpr uint8_t IN_BUTTON_NO_BOUNCE  = 2;    // Без антидребезга (кнопка на GND)
    constexpr uint8_t IN_BUTTON_TRIGGER    = 4;    // Аппаратная защита - триггер Шмитта
    constexpr uint8_t IN_BUTTON_MODE       = 7;    // Переключатель режима (кнопка на GND)

    /**
     * Выход. К светодиоду.
     */
    constexpr uint8_t OUT_LED              = 8;

    /**
     * Базовый абстрактный класс кнопки
     */
    class BaseButton
    {
    public:
        using Callback = void (*)();

        explicit BaseButton(uint8_t pin_in, bool active_level = LOW, uint32_t delay_bounce = 0);
        virtual ~BaseButton() = default;

        virtual void make();                // Инициализация
        virtual void scan() = 0;            // Ожидать нажатия

        void set_callback(Callback cb);     // Колбек по нажатии
        bool is_pressed() const;

    protected:
        uint8_t pin_in;                     // Пин на плате
        bool active_level = LOW;            // Кнопка нажата когда GND
        uint32_t delay_anti_bounce_ms = 0;  // Задержка антидребезг. Использует кнопка выбора режима
        Callback on_press = nullptr;
        bool pressed_state = false;

        void trigger();
    };

    /**
     * Кнопка без защиты от дребезга
     */
    class RawButton : public BaseButton
    {
    public:
        explicit RawButton(uint8_t pin_in, bool active_level = LOW);
        void scan() override;

    private:
        bool last_state = HIGH;
    };

    /**
     * Кнопка с аппаратной защитой (триггер Шмитта)
     */
    class TriggerButton : public BaseButton
    {
    public:
        explicit TriggerButton(uint8_t pin_in, bool active_level = HIGH);
        void scan() override;

    private:
        bool last_state = LOW;
    };

    /**
     * Выбор режима. Кнопка с защитой от дребезга по таймеру
     */
    class SelectMode : public BaseButton
    {
    public:
        explicit SelectMode(uint8_t pin_in, uint32_t delay_bounce = 50, uint8_t modes_count = 2);
        void scan() override;
        uint8_t get_mode() const;

    private:
        uint32_t last_change_ms = 0;
        bool last_reading = HIGH;
        bool stable_state = HIGH;

        uint8_t mode = 0;
        uint8_t max_modes = 2;
    };
}
