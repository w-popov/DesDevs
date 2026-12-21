#pragma once

#include "Arduino.h"

namespace hw2
{
    
    /**
     * Фильтр Калмана 2 порядка.
     *
     * @details Матричные уравнения раскрыты в скалярные выражения:
     *          * В памяти хранится только матрица ошибки оценки P[2][2]
     *          * Матрицы F, H, I не выделяются как массивы, умножение на 0 и 1 опущено.
     *          * Диагональная матрица шума процесса Q представлена скалярами Q_x и Q_v,
     *            а вектор усиления Калмана K локальными переменными K0 и K1.
     */
    class Kalman2
    {
    private:
        float n_adc;     // Текущее значение АЦП (N_ацп)
        float v_r;       // Скорость изменения показаний АЦП
        float P[2][2];   // Матрица ошибки оценки P
        float q_adc;     // Дисперсия шума процесса значений АЦП
        float q_v;       // Дисперсия шума процесса по скорости изменения
        float r_meas;    // Дисперсия шума измерений АЦП
    
    public:
        /**
         * Инициализация
         */
        void init(float start_value, float q_adc, float q_v, float r_noise);

        /**
         * Шаг фильтрации. 
         */
        float filter_step(float z_k, float dt);
    };

    /**
     * Для графиков в Arduino IDE
     */
    void print_info(int raw, float filtered, float scaled);

    /**
     * @brief Линейное масштабирование значения с ограничением выходного диапазона.
     *        Аналог стандартной функции map() c поддержкой типов float.
     *        Исключает выход результата за пределы [out_min, out_max].
     * 
     * @param x Входное значение
     * @param in_min Нижняя граница входного диапазона
     * @param in_max Верхняя граница входного диапазона
     * @param out_min Нижняя граница выходной шкалы
     * @param out_max Верхняя граница выходной шкалы
     * @return Масштабированное значение в пределах [out_min, out_max]
     */
    template <typename T>
    T map_constrained(T x, T in_min, T in_max, T out_min, T out_max)
    {
        if (in_max == in_min)
            return out_min;

        T result = (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;

        return constrain(result, min(out_min, out_max), max(out_min, out_max));
    }

}