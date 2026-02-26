#include <xc.h>

#define _XTAL_FREQ 8000000
#pragma config FOSC = INTRC_NOCLKOUT
#pragma config WDTE = OFF
#pragma config PWRTE = OFF
#pragma config MCLRE = ON
#pragma config CP = OFF
#pragma config CPD = OFF
#pragma config BOREN = OFF
#pragma config IESO = OFF
#pragma config FCMEN = OFF
#pragma config LVP = OFF
// ================= UART FUNCTIONS =================
void UART_Init(void)
{
    TRISC6 = 0;   // TX
    TRISC7 = 1;   // RX

    SPBRG = 51;   // 9600 baud @ 8 MHz
    BRGH  = 1;
    SYNC  = 0;
    SPEN  = 1;
    TXEN  = 1;
    CREN  = 1;
}

void UART_Write(char data)
{
    while(!TXIF);
    TXREG = data;
}

void UART_Write_Text(const char *text)
{
    while(*text)
        UART_Write(*text++);
}

char UART_Read(void)
{
    while(!RCIF);
    return RCREG;
}

// ================= MAIN PROGRAM =================
void main(void)
{
    // Disable analog
    ANSEL  = 0;
    ANSELH = 0;

    // Internal oscillator 8 MHz
    OSCCON = 0b01110010;

    // LED
    TRISB0 = 0;
    RB0 = 0;

    UART_Init();

    char connected = 0;   // Bluetooth connection flag

    while(1)
    {
        char cmd = UART_Read();

        // Send Bluetooth Ready ONLY ONCE
        if(!connected)
        {
            UART_Write_Text("Bluetooth \r\n");
            connected = 1;
        }

        if(cmd == '1')
        {
            RB0 = 1;
            UART_Write_Text("LED ON\r\n");
        }
        else if(cmd == '0')
        {
            RB0 = 0;
            UART_Write_Text("LED OFF\r\n");
        }
        
    }
}