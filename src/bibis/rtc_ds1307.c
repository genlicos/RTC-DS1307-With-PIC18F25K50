/******************************************************************************
 * Biblioteca: RTC DS1307 (rtc_ds1307.c)
 * Autor: Elison Nogueira
 * Data: 18/11/2024
 *
 * Descrição:
 * Implementação da leitura e escrita de data/hora no DS1307 via I2C. Os
 * registradores 0x00 a 0x06 são acessados em sequência (auto-incremento) e
 * convertidos entre BCD e decimal.
 *
 * Dependências:
 * - Biblioteca I2C do mikroC PRO for PIC (I2C1_*)
 * - Biblioteca Conversions do mikroC (Dec2Bcd, Bcd2Dec16)
 *
 * Limitações:
 * - Não trata o modo 12 h (AM/PM) nem a RAM interna do DS1307
 *****************************************************************************/

#include "rtc_ds1307.h"                                                         // Definições e protótipos do RTC

// Nomes abreviados dos dias da semana (domingo = 1)
char *WEEKDAY_NAMES[] = {"DOM", "SEG", "TER", "QUA", "QUI", "SEX", "SAB"};      // Índice 0 = domingo

// Grava data/hora no DS1307 e configura a saída SQW em 4,096 kHz
void rtc_set_time(rtc_time_t *time) {
    I2C1_Start();                                                               // Inicia comunicação
    I2C1_Wr(DS1307_ADDRESS);                                                    // Endereço de escrita do RTC
    I2C1_Wr(DS1307_REG_GERAL);                                                  // Aponta para o registrador 0

    I2C1_Wr(Dec2Bcd(time->seconds));                                            // Segundos (CH = 0 liga o oscilador)
    I2C1_Wr(Dec2Bcd(time->minutes));                                            // Minutos
    I2C1_Wr(Dec2Bcd(time->hours));                                              // Horas (bit 6 = 0: modo 24 h)
    I2C1_Wr(Dec2Bcd(time->weekday));                                            // Dia da semana (1-7)
    I2C1_Wr(Dec2Bcd(time->day));                                                // Dia
    I2C1_Wr(Dec2Bcd(time->month));                                              // Mês
    I2C1_Wr(Dec2Bcd(time->year));                                               // Ano
    I2C1_Wr(DS1307_SQWE_ON | DS1307_FREQ_4096HZ);                               // Controle: SQW ligado, 4,096 kHz

    I2C1_Stop();                                                                // Finaliza comunicação
}

// Lê data/hora atual do DS1307 (registradores 0x00 a 0x06)
void rtc_get_time(rtc_time_t *time) {
    I2C1_Start();                                                               // Inicia comunicação
    I2C1_Wr(DS1307_ADDRESS);                                                    // Endereço de escrita do RTC
    I2C1_Wr(DS1307_REG_GERAL);                                                  // Aponta para o registrador 0

    I2C1_Repeated_Start();                                                      // Reinicia comunicação
    I2C1_Wr(DS1307_ADDRESS | 0x01);                                             // Endereço de leitura do RTC

    time->seconds = Bcd2Dec16(I2C1_Rd(1));                                      // Lê e converte segundos
    time->minutes = Bcd2Dec16(I2C1_Rd(1));                                      // Lê e converte minutos
    time->hours = Bcd2Dec16(I2C1_Rd(1));                                        // Lê e converte horas
    time->weekday = Bcd2Dec16(I2C1_Rd(1));                                      // Lê e converte dia da semana
    time->day = Bcd2Dec16(I2C1_Rd(1));                                          // Lê e converte dia
    time->month = Bcd2Dec16(I2C1_Rd(1));                                        // Lê e converte mês
    time->year = Bcd2Dec16(I2C1_Rd(0));                                         // Lê e converte ano (NACK no último)

    I2C1_Stop();                                                                // Finaliza comunicação
}
