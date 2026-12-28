#pragma once

#include "Arduino.h"

namespace hw3
{
    // Диапазон грустного смайлика до (включительно)
    constexpr uint16_t GRUMPY_VALUE = 4;
    
    // Cпокойного смайлика от (включительно)
    constexpr uint16_t NORMAL_VALUE_FROM = 5;
    // Cпокойного смайлика до (включительно)
    constexpr uint16_t NORMAL_VALUE_TO = 7;

    // Веселого смайлика от (включительно)
    constexpr uint16_t FUNNY = 8;

    /**
     * @brief Установить бит
     * @param registr регистр
     * @param bit номер бита
     */
    inline void setb(volatile uint8_t& registr, uint8_t bit) 
    {
        registr |= (1U << bit);
    }

    /**
     * @brief Снять бит
     * @param registr регистр
     * @param bit номер бита
     */
    inline void clrb(volatile uint8_t& registr, uint8_t bit)
    {
        registr &= ~(1U << bit);
    }

    /**
     * @brief Чтение бита
     * @param registr регистр
     * @param bit номер бита
     */
    constexpr bool readb(volatile const uint8_t registr, uint8_t bit)
    {
        return (registr >> bit) & 1U;
    }
    
    // Размер матрицы WS2812B 16x16
    constexpr uint16_t SIZE_MATRIX =    16;

    // Количество светодиодов 256
    constexpr uint16_t NUM_LEDS    =    SIZE_MATRIX * SIZE_MATRIX;

    // Размер буффера хранения 3 байт (G,R,B) на один светодиод
    constexpr uint16_t SIZE_BUFFER =    NUM_LEDS * 3;

    // Буфер кадра
    extern uint8_t frame_buf[SIZE_BUFFER];

    /**
     * Таблица кодирования бит данных.
     * Согласно протоколу led матрицы, лог. 0 это [250 нс +5V, 750 нс 0V];
     * лог 1 это [750 нс +5V, 250 нс 0V]. Комбинации индексов (0-3) из этого массива позволяют перекодировать
     * комбинации двух бит данных в байт spi.
     */ 
    extern const uint8_t look_up_table_spi[4];

    /* ======= Смайлики: ======= */

    // Веселый
    extern const uint32_t frame_funny[256] PROGMEM;
    
    // Спокойный
    extern const uint32_t frame_normal[256] PROGMEM;
     
    // Грустный
    extern const uint32_t frame_grumpy[256] PROGMEM;


    // Настройка spi
    void spi_init();

    // Отправка байта по spi
    inline void sendb_spi(uint8_t data)
    {
        SPDR = data;
        while (!(SPSR & (1 << SPIF)));
    }

    /**
     * @brief Отправка кадра в матрицу
     * @param buf буффер 
     */
    void print_frame(const uint8_t *buf);

    /**
     * @brief Задать цвет (G,R,B) светодиоду
     * @param *buf указатель на буффер
     * @param index индекс светодиода в буфере
     * @param r,g,b цвет
     */
    void set_color(uint8_t *buf, uint16_t index, uint8_t r, uint8_t g, uint8_t b);

    /**
     * @brief Загрузка кадра из PROGMEM в буфер
     * @param buf указатель на буфер
     * @param progmem_frame_array указатель на массив кадров в PROGMEM
     * @param num_leds количество светодиодов в кадре
     */
    void load_progmem_frame(uint8_t *buf, const uint32_t *progmem_frame_array, size_t num_leds);


    /**
     * @brief Загрузить кадр в буффер в зависимости 
     *        от уровня освещенности
     * @param buffer буффер
     * @param value уровень освещенности
     * @return загруженный буффер
     */
    const uint8_t *lighting_level(uint8_t *buffer, uint16_t value);

}