/******************************************************************************
 * Biblioteca: LCD I2C (lcd_i2c.c)
 * Autor: Elison Nogueira
 * Data: 18/11/2024
 *
 * Descrição:
 * Implementação das funções para controle de display LCD HD44780 via I2C
 * usando o expansor PCF8574, em modo 4 bits. Suporta displays 16x2 e 20x4.
 * Cada byte vai numa transação I2C só (enviar): dois nibbles, cada um com um
 * pulso no EN (pulso). I2C_LCD_Out posiciona o cursor uma vez e manda o texto
 * em seguida (o LCD avança o cursor sozinho).
 *
 * Dependências:
 * - Biblioteca I2C do mikroC PRO for PIC (I2C1_*)
 * - Display LCD HD44780 com módulo I2C PCF8574 (endereço 0x4E)
 *
 * Limitações:
 * - Apenas escrita (não lê o busy flag do LCD; usa atrasos fixos)
 *****************************************************************************/

#include "lcd_i2c.h"                                                            // Protótipos e comandos do LCD

#define LCD_RS              0x01                                                // P0 do PCF8574: RS (0 = comando, 1 = dado)
#define LCD_EN              0x04                                                // P2 do PCF8574: EN (pulso de escrita)
#define LCD_LUZ             0x08                                                // P3 do PCF8574: backlight ligado

// Endereço da 1ª coluna de cada linha (16x2 e 20x4)
const char LINHA_LCD[4] = {_LCD_FIRST_ROW, _LCD_SECOND_ROW,                     // Linhas 1 e 2
                           _LCD_THIRD_ROW, _LCD_FOURTH_ROW};                    // Linhas 3 e 4

// Um nibble (bits 7-4 de v) com o RS indicado: EN em 1 e depois em 0
static void pulso(char v, char rs) {
    v = (v & 0xF0) | rs | LCD_LUZ;                                              // Nibble, RS e backlight
    I2C1_Wr(v | LCD_EN);                                                        // EN = 1: o LCD prepara a leitura
    I2C1_Is_Idle();                                                             // Aguarda barramento livre
    Delay_us(50);                                                               // Tempo para processamento do nibble
    I2C1_Wr(v);                                                                 // EN = 0: o LCD lê o nibble
    I2C1_Is_Idle();                                                             // Aguarda barramento livre
}

// Um byte (rs = 0 comando, LCD_RS dado) em dois nibbles numa transação
static void enviar(char b, char rs) {
    I2C1_Start();                                                               // Inicia comunicação I2C
    I2C1_Is_Idle();                                                             // Aguarda barramento livre
    I2C1_Wr(LCD_ADDR);                                                          // Endereça o PCF8574
    I2C1_Is_Idle();                                                             // Aguarda barramento livre
    pulso(b, rs);                                                               // Nibble alto
    Delay_us(100);                                                              // Tempo entre nibbles
    pulso(b << 4, rs);                                                          // Nibble baixo
    I2C1_Stop();                                                                // Encerra comunicação I2C
}

// Envia comando para o LCD via barramento I2C em modo 4 bits
void I2C_LCD_Cmd(char cmd) {
    enviar(cmd, 0);                                                             // RS = 0: comando
    if(cmd == _LCD_CLEAR || cmd == _LCD_RETURN_HOME)                            // Clear/Home: 1,52 ms (HD44780)
        Delay_ms(2);                                                            // Aguarda processamento completo
}

// Posiciona o cursor na linha "row" (1 a 4), coluna "column" (1 em diante)
static void posicionar(char row, char column) {
    I2C_LCD_Cmd(LINHA_LCD[(row - 1) & 3] + column - 1);                         // Endereço da DDRAM
}

// Posiciona cursor e escreve caractere na posição especificada
void I2C_LCD_Chr(char row, char column, char chr) {
    posicionar(row, column);                                                    // Linha e coluna
    enviar(chr, LCD_RS);                                                        // RS = 1: dado
}

// Escreve caractere na posição atual do cursor
void I2C_LCD_Chr_Cp(char chr) {
    enviar(chr, LCD_RS);                                                        // RS = 1: dado
}

// Posiciona cursor e escreve string a partir da posição especificada
void I2C_LCD_Out(char row, char col, char *text) {
    posicionar(row, col);                                                       // Uma vez: o LCD avança sozinho
    I2C_LCD_Out_Cp(text);                                                       // Texto
}

// Escreve string a partir da posição atual do cursor
void I2C_LCD_Out_Cp(char *text) {
    while(*text) {                                                              // Enquanto houver caracteres
        enviar(*text++, LCD_RS);                                                // Escreve e avança
    }
}

// Inicializa display LCD no modo 4 bits via I2C
void I2C_LCD_Init() {
    char i;                                                                     // Tentativa

    I2C1_Start();                                                               // Inicia comunicação I2C
    I2C1_Is_Idle();                                                             // Aguarda barramento livre
    I2C1_Wr(LCD_ADDR);                                                          // Endereça o controlador do LCD
    I2C1_Is_Idle();                                                             // Aguarda confirmação
    Delay_ms(3);                                                                // Aguarda 3 ms para estabilizar
    for(i = 0; i < 3; i++) {                                                    // Três vezes 0x30: interface 8 bits
        pulso(0x30, 0);                                                         // Pulso EN com 0x30
        Delay_ms(1);                                                            // Delay entre comandos de inicialização
    }
    pulso(0x20, 0);                                                             // 0x20: interface 4 bits
    I2C1_Stop();                                                                // Encerra comunicação I2C
    Delay_ms(1);                                                                // Aguarda processamento final da interface

    // Configura parâmetros de operação do LCD
    I2C_LCD_Cmd(0x28);                                                          // Configura: 4 bits, 2 linhas, matriz 5x7
    I2C_LCD_Cmd(0x06);                                                          // Configura cursor para incrementar à direita
    I2C_LCD_Cmd(_LCD_CURSOR_OFF);                                               // Desliga o cursor
    I2C_LCD_Cmd(_LCD_CLEAR);                                                    // Limpa display e posiciona cursor no início
}
