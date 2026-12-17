#include "hw1.h"

namespace hw1
{
    //////////////////////////////////////////////////////////////////////////////////
    // Базовый
    //////////////////////////////////////////////////////////////////////////////////
    BaseButton::BaseButton(uint8_t pin_in, bool active_level, uint32_t delay_bounce)
        : pin_in(pin_in), active_level(active_level), delay_anti_bounce_ms(delay_bounce) { }

    void BaseButton::make()
    {
        pinMode(pin_in, INPUT_PULLUP);
    }

    void BaseButton::set_callback(Callback cb)
    {
        on_press = cb;
    }

    bool BaseButton::is_pressed() const
    {
        return pressed_state;
    }

    void BaseButton::trigger()
    {
        if (on_press)
        {
            on_press();
        }
    }

    //////////////////////////////////////////////////////////////////////////////////
    // Без защиты от дребезга
    //////////////////////////////////////////////////////////////////////////////////
    RawButton::RawButton(uint8_t pin_in, bool active_level) 
    : BaseButton(pin_in, active_level, 0), last_state(!active_level) { }
    

    void RawButton::scan()
    {
        bool current_state = digitalRead(pin_in);
        if (current_state != last_state)
        {
            last_state = current_state;
            pressed_state = (current_state == active_level);
            trigger();
        }
    }

    //////////////////////////////////////////////////////////////////////////////////
    // Аппаратная защита. Триггер Шмитта
    //////////////////////////////////////////////////////////////////////////////////
    TriggerButton::TriggerButton(uint8_t pin_in, bool active_level)
        : BaseButton(pin_in, active_level, 0), last_state(!active_level) { }

    void TriggerButton::scan()
    {
        bool current_state = digitalRead(pin_in);
        if (current_state != last_state)
        {
            last_state = current_state;
            pressed_state = (current_state == active_level);
            trigger();
        }
    }

    //////////////////////////////////////////////////////////////////////////////////
    // Выбор режима
    //////////////////////////////////////////////////////////////////////////////////
    SelectMode::SelectMode(uint8_t pin_in, uint32_t delay_bounce, uint8_t modes_count)
        : BaseButton(pin_in, LOW, delay_bounce), max_modes(modes_count) { }

    uint8_t SelectMode::get_mode() const
    {
        return mode;
    }

    /**
     * Опрашивает кнопку переключения режимов, фильтрует дребезг контактов по таймеру и
     * при подтвержденном нажатии циклически меняет режим вызывая коллбек
     */
    void SelectMode::scan()
    {
        bool current_reading = digitalRead(pin_in);

        if (current_reading != last_reading)
        {
            last_change_ms = millis();
            last_reading = current_reading;
        }

        if ((millis() - last_change_ms) >= delay_anti_bounce_ms)
        {
            if (current_reading != stable_state)
            {
                stable_state = current_reading;
                pressed_state = (stable_state == active_level);

                if (pressed_state)
                {
                    mode = (mode + 1) % max_modes;
                    trigger();
                }
            }
        }
    }
}
