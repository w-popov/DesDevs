#include "Kalman.h"

const int SENSOR_PIN = A0;

hw2::Kalman2 filter;

// Калибровочные границы рабочего диапазона
constexpr int min_value = 150;
constexpr int max_value = 943;

unsigned long last_time = 0;
constexpr int INTERVAL = 100;               // 100 мс (10 раз/с)
constexpr float DT = INTERVAL / 1000.0;     // dt = 0.1 с


void setup() 
{
    Serial.begin(115200);
    int raw = analogRead(SENSOR_PIN);
  
    // q_adc = 0.05, q_v = 0.01, R_изм = 150
    filter.init(raw, 0.05, 0.01, 150.0);
}

void loop() 
{
  if (millis() - last_time >= INTERVAL)
  {
        last_time = millis();
        int raw = analogRead(SENSOR_PIN);
        float filtered_value = filter.filter_step(raw, DT);
        float scaled_value = hw2::map_constrained<float>(filtered_value, min_value, max_value, 0.0, 10.0);
        hw2::print_info(raw, filtered_value, scaled_value);
  }
}
