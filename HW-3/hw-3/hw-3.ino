#include "ledmatrix.h"
#include "Kalman.h"

constexpr int SENSOR_PIN = A0;

hw2::Kalman2 filter;

// Границы рабочего диапазона фильтра Калмана для масштабирования
constexpr int min_value = 150;
constexpr int max_value = 943;

constexpr int INTERVAL = 50;               // 50 мс
constexpr float DT = INTERVAL / 1000.0;    // dt = 0.05 с

void setup() 
{
    hw3::spi_init();
    int raw = analogRead(SENSOR_PIN);
  
    /**
     * q_adc = 0.05, q_v = 0.01, R_изм = 150
     * Инициализация фильтра Калмана с начальными параметрами
     * q_adc - дисперсия шума процесса значений АЦП
     * q_v - дисперсия шума процесса по скорости изменения
     * R_изм - дисперсия шума измерений АЦП
    */ 
    filter.init(raw, 0.05, 0.01, 150.0);
}

void loop() 
{
    int raw = analogRead(SENSOR_PIN);
    float filtered_value = filter.filter_step(raw, DT);
    float scaled_value = hw2::map_constrained<float>(filtered_value, min_value, max_value, 0.0, 10.0);
    uint16_t scaled_value_int = static_cast<uint16_t>(scaled_value);

    if (scaled_value_int <= 4)
    {
        hw3::load_progmem_frame(hw3::frame_buf, hw3::frame_grumpy, hw3::NUM_LEDS);
    }
    else if (scaled_value_int >= 5 && scaled_value_int <= 7)
    {
        hw3::load_progmem_frame(hw3::frame_buf, hw3::frame_normal, hw3::NUM_LEDS);
    }
    else
    {
        hw3::load_progmem_frame(hw3::frame_buf, hw3::frame_funny, hw3::NUM_LEDS);
    }
    hw3::print_frame(hw3::frame_buf);
    _delay_ms(50);
}