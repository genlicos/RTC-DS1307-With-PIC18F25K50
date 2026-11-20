/******************************************************************************
 * Biblioteca: RTC DS1307 (rtc_ds1307.h)
 * Autor: Elison Nogueira
 * Data: 18/11/2024
 *
 * Descrição:
 * Interface para leitura e escrita de data/hora no relógio de tempo real
 * DS1307 via I2C (formato 24 h, ano com dois dígitos).
 *
 * Dependências:
 * - Biblioteca I2C do mikroC PRO for PIC (I2C1_*)
 * - Biblioteca Conversions do mikroC (Dec2Bcd, Bcd2Dec16)
 *
 * Limitações:
 * - Não trata o modo 12 h (AM/PM) nem a RAM interna do DS1307
 *****************************************************************************/

#ifndef RTC_DS1307_H
#define RTC_DS1307_H                                                            // Evita inclusão duplicada

// --- Endereços e registradores do DS1307 ---
#define DS1307_ADDRESS     0xD0                                                 // Endereço I2C de escrita (leitura = 0xD1)
#define DS1307_REG_GERAL   0x00                                                 // Primeiro registrador (segundos)
#define DS1307_REG_CONTROL 0x07                                                 // Registrador de controle (SQW/OUT)

// --- Controle da onda quadrada (registrador 0x07) ---
#define DS1307_SQWE_ON     0x10                                                 // Habilita a saída SQW/OUT
#define DS1307_FREQ_4096HZ 0x01                                                 // RS1..RS0 = 01: 4,096 kHz

// Nomes dos dias da semana (índice = weekday - 1)
extern char *WEEKDAY_NAMES[];                                                   // Definido em rtc_ds1307.c

// Estrutura para armazenar data/hora (valores decimais)
typedef struct {                                                                // Campos em decimal (o driver converte BCD)
    unsigned short seconds;                                                     // Segundos (0-59)
    unsigned short minutes;                                                     // Minutos (0-59)
    unsigned short hours;                                                       // Horas (0-23)
    unsigned short weekday;                                                     // Dia da semana (1 = domingo ... 7)
    unsigned short day;                                                         // Dia do mês (1-31)
    unsigned short month;                                                       // Mês (1-12)
    unsigned short year;                                                        // Ano com dois dígitos (0-99)
} rtc_time_t;                                                                   // Tipo da data/hora

// Protótipos das funções
void rtc_set_time(rtc_time_t *time);                                            // Grava data/hora e liga o SQW
void rtc_get_time(rtc_time_t *time);                                            // Lê data/hora atual

#endif
