/******************************************************************************
 * Projeto: Relógio de Tempo Real com DS1307 e display LCD I2C
 * Autor: Elison Nogueira - elison3@gmail.com
 * Data de Criação: 18/11/2024
 * Versão: 1.1
 * Plataforma: PIC18F25K50 (Microchip)
 * Compilador: mikroC Pro for PIC v7.6.0
 *
 * Descrição:
 * Ajusta o RTC DS1307 com uma data/hora inicial e exibe hora, dia da semana
 * e data em um display LCD 16x2 via I2C.
 *
 * Hardware Necessário:
 * - Microcontrolador PIC18F25K50 (48 MHz: cristal 16 MHz + PLL 3x)
 * - RTC DS1307 com cristal de 32.768 kHz e bateria CR2032
 * - Display LCD 16x2 com módulo I2C PCF8574
 * - Resistores de pull-up de 4,7 kOhm no SDA e SCL
 * - Fonte de alimentação 5V
 *
 * Funcionalidades:
 * - Ajuste inicial de data e hora do DS1307
 * - Exibição de hora, dia da semana e data no LCD
 * - Atualização do display a cada 250 ms
 *
 * Referências:
 * - Datasheet DS1307
 * - Datasheet PIC18F25K50
 * - Documentação do MikroC Pro for PIC
 *
 * Configurações dos Registradores iniciais:
 * - CONFIG1L : $300000 : 0x0023
 * - CONFIG1H : $300001 : 0x0002
 * - CONFIG2L : $300002 : 0x005F
 * - CONFIG2H : $300003 : 0x003C
 * - CONFIG3H : $300005 : 0x00C1
 * - CONFIG4L : $300006 : 0x0081
 * - CONFIG5L : $300008 : 0x000F
 * - CONFIG5H : $300009 : 0x00C0
 * - CONFIG6L : $30000A : 0x000F
 * - CONFIG6H : $30000B : 0x00E0
 * - CONFIG7L : $30000C : 0x000F
 * - CONFIG7H : $30000D : 0x0040
 *
 * Última Modificação:
 * 19/11/2026 - Cabeçalho padrão; MCU a 48 MHz (PLL ligado no CONFIG1L);
 *              ANSELx = 0; buffer da hora com 9 bytes; removido Ltrim()
 *              aplicado a números (sprintf recebe unsigned int); data
 *              inicial 19/11/26 (quinta-feira)
 *****************************************************************************/

// Inclusão das bibliotecas
#include "bibis/rtc_ds1307.h"                                                   // Biblioteca do RTC DS1307
#include "bibis/lcd_i2c.h"                                                      // Biblioteca do LCD I2C

// Função principal
void main()
{
    // Variáveis locais
    char time_txt[9];                                                           // Buffer "hh:mm:ss" + terminador nulo
    rtc_time_t time;                                                            // Data e hora do RTC

    // Data e hora iniciais
    time.hours = 14;                                                            // Hora inicial (formato 24h)
    time.minutes = 20;                                                          // Minutos iniciais
    time.seconds = 2;                                                           // Segundos iniciais
    time.weekday = 5;                                                           // 1 = Domingo, ..., 7 = Sábado
    time.day = 19;                                                              // Dia do mês
    time.month = 11;                                                            // Mês
    time.year = 26;                                                             // Ano (dois dígitos)

    // Inicializacao
    ANSELA = 0;                                                                 // Configura PORTA como digital
    ANSELB = 0;                                                                 // PORTB digital (RB0/RB1 = SDA/SCL do I2C)
    ANSELC = 0;                                                                 // Configura PORTC como digital
    I2C1_Init(100000);                                                          // Inicializa I2C em 100 kHz
    I2C_LCD_Init();                                                             // Inicializa LCD
    rtc_set_time(&time);                                                        // Configura RTC com a hora inicial

    // Loop principal
    while(1)                                                                    // Repete indefinidamente
    {
        rtc_get_time(&time);                                                    // Lê hora atual

        // Hora na linha 1
        sprintf(time_txt, "%02u:%02u:%02u", (unsigned int)time.hours,           // Formata hora
                (unsigned int)time.minutes, (unsigned int)time.seconds);        // (sprintf exige unsigned int)
        I2C_LCD_Out(1, 1, time_txt);                                            // Exibe hora
        I2C_LCD_Out(1, 14, WEEKDAY_NAMES[time.weekday - 1]);                    // Exibe dia da semana

        // Data na linha 2
        sprintf(time_txt, "%02u/%02u/%02u", (unsigned int)time.day,             // Formata data
                (unsigned int)time.month, (unsigned int)time.year);             // (sprintf exige unsigned int)
        I2C_LCD_Out(2, 1, time_txt);                                            // Exibe data

        Delay_ms(250);                                                          // Atualiza a cada 250 ms
    }
}
