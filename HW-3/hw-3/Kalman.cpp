#include "Kalman.h"

namespace hw2
{

    /**
     * Для графиков arduino ide
     */
    void print_info(int raw, float filtered, float scaled) 
    {
        Serial.print(F("с АЦП:"));
        Serial.print(raw);
        Serial.print(F("\tФильтрованный:"));
        Serial.print(filtered, 1);
        Serial.print(F("\t0-10:"));
        Serial.println(scaled, 1);
    }

    /**
     * Инициализация
     */
    void Kalman2::init(float start_value, float q_adc, float q_v, float r_noise) 
    {
        n_adc = start_value;
        v_r = 0.0;
        this->q_adc = q_adc;
        this->q_v = q_v;
        r_meas = r_noise;

        // Начальная матрица ошибки оценки P_0
        P[0][0] = 10.0; 
        P[0][1] = 0.0; // P_11 = 10, P_12 = 0
        P[1][0] = 0.0;
        P[1][1] = 10.0; // P_21 = 0,  P_22 = 10
    };

    /**
     * Шаг фильтрации. 
     * z_k новое измерение АЦП, dt шаг времени в секундах
     */
    float Kalman2::filter_step(float z_k, float dt) 
    {
        // Предсказание
        n_adc = n_adc + dt * v_r;

        // Прогноз матрицы ошибки оценки
        P[0][0] += dt * (P[1][0] + P[0][1] + dt * P[1][1]) + q_adc; // P_11,k
        P[0][1] += dt * P[1][1];                                    // P_12,k
        P[1][0] += dt * P[1][1];                                    // P_21,k
        P[1][1] += q_v;                                             // P_22,k

        // Корректировка:

        // Вычисление ошибки прогноза
        float y_k = z_k - n_adc;

        // Вычисление дисперсии инновации
        float S_k = P[0][0] + r_meas;

        // Расчет вектора коэффициентов усиления Калмана
        float K1 = P[0][0] / S_k;
        float K2 = P[1][0] / S_k;

        // Уточнение вектора состояния
        n_adc += K1 * y_k;
        v_r   += K2 * y_k;

        // Обновление матрицы ошибки оценки
        float p11_temp = P[0][0];
        float p12_temp = P[0][1];

        P[0][0] -= K1 * p11_temp; // P_11,k
        P[0][1] -= K1 * p12_temp; // P_12,k
        P[1][0] -= K2 * p11_temp; // P_21,k
        P[1][1] -= K2 * p12_temp; // P_22,k

        return n_adc;
    }
}