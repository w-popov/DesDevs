#include "ledmatrix.h"

namespace hw3
{
    // Буфер кадра
    uint8_t frame_buf[SIZE_BUFFER] = {0};
    

    // Настройка spi
    void spi_init()
    {
        // Порт
        setb(DDRB, PB2);    // Пин D10 (SS) выход
        setb(DDRB, PB3);    // Пин D11, (MOSI) выход данных. Подключается вход DIN матрицы
        setb(DDRB, PB5);    // Пин D13, SCK на выход
        clrb(PORTB, PB3);   // MOSI (D11) к 0
        // spi режим master
        clrb(SPCR, SPE);    // Выключить SPI на время настройки
        clrb(SPCR, SPIE);   // Прерывания SPI отключены
        clrb(SPCR, DORD);   // Порядок передачи старшим битом вперед
        setb(SPCR, MSTR);   // Режим master
        clrb(SPCR, CPOL);   // CPOL = 0 режим SPI_MODE1
        setb(SPCR, CPHA);   // CPHA = 1 режим SPI_MODE1
        clrb(SPCR, SPR1);   // Делитель частоты на 4
        clrb(SPCR, SPR0);   // Частота SPI = 16 МГц / 4 = 4 МГц 250 нс на бит
        SPSR = 0;           // SPI2X = 0 без удвоения частоты

        setb(SPCR, SPE);    // Включить SPI
    }


    /**
     * @brief Отправка кадра в матрицу
     * @param buf буффер 
     */
    void print_frame(uint8_t *buf)
    {
        uint8_t *ptr_begin = buf;               // Начало буффера
        uint8_t *ptr_end = buf + SIZE_BUFFER;   // Конец буффера

        cli();  // Отключить прерывания

        while (ptr_begin < ptr_end)
        {
            uint8_t current_color = *ptr_begin;
            ptr_begin++;
            
            // Отправка 4 пар бит
            sendb_spi(look_up_table_spi[(current_color >> 6) & 0b00000011]);
            sendb_spi(look_up_table_spi[(current_color >> 4) & 0b00000011]);
            sendb_spi(look_up_table_spi[(current_color >> 2) & 0b00000011]);
            sendb_spi(look_up_table_spi[current_color & 0b00000011]);
        }
        
        sei();
        _delay_us(300);     // RESET. Защелка данных на матрице
    }


    /**
     * @brief Задать цвет (G,R,B) светодиоду
     * @param *buf указатель на буффер
     * @param index индекс светодиода в буфере
     * @param r,g,b цвет
     */
    void set_color(uint8_t *buf, uint16_t index, uint8_t r, uint8_t g, uint8_t b)
    {
        if (index >= NUM_LEDS)
            return;
        uint16_t offset = index * 3;
        buf[offset] = g;
        buf[offset + 1] = r;
        buf[offset + 2] = b;
    }


    /**
     * @brief Загрузка кадра из PROGMEM в буфер
     * @param buf указатель на буфер
     * @param progmem_frame_array указатель на массив кадров в PROGMEM
     * @param num_leds количество светодиодов в кадре
     */
    void load_progmem_frame(uint8_t *buf, const uint32_t *progmem_frame_array, size_t num_leds)
    {
        for (size_t i = 0; i < num_leds; ++i)
        {
            uint32_t color = pgm_read_dword(&progmem_frame_array[i]);
            uint8_t r = (color >> 16) & 0xFF;
            uint8_t g = (color >> 8) & 0xFF;
            uint8_t b = color & 0xFF;
            set_color(buf, i, r, g, b);
        }
    }

}