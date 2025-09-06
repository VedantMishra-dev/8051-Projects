#include <REGX51.H>

sbit RS = P3^0;
sbit EN = P3^1;
#define LCD_PORT P2   // P2.4–P2.7 connected to LCD D4–D7

// Small delay
void delay(unsigned int t) {
    unsigned int i,j;
    for(i=0;i<t;i++) for(j=0;j<1275;j++);
}

void lcd_pulse(void) {
    EN = 1; delay(1);
    EN = 0;
}

void lcd_cmd(unsigned char cmd) {
    RS = 0;
    LCD_PORT = (LCD_PORT & 0x0F) | (cmd & 0xF0); // upper nibble
    lcd_pulse();
    delay(2);
    LCD_PORT = (LCD_PORT & 0x0F) | ((cmd<<4) & 0xF0); // lower nibble
    lcd_pulse();
    delay(2);
}

void lcd_data(unsigned char dat) {
    RS = 1;
    LCD_PORT = (LCD_PORT & 0x0F) | (dat & 0xF0);
    lcd_pulse();
    delay(2);
    LCD_PORT = (LCD_PORT & 0x0F) | ((dat<<4) & 0xF0);
    lcd_pulse();
    delay(2);
}

void lcd_string(char *s) {
    while(*s) {
        lcd_data(*s++);
    }
}

void lcd_number(unsigned char num) {
    // Convert number (0–255) to decimal ASCII
    lcd_data((num/100)+'0');
    lcd_data(((num/10)%10)+'0');
    lcd_data((num%10)+'0');
}

void lcd_init(void) {
    delay(20);
    lcd_cmd(0x02); // return home
    lcd_cmd(0x28); // 4-bit, 2 line
    lcd_cmd(0x0C); // display ON, cursor off
    lcd_cmd(0x06); // entry mode
    lcd_cmd(0x01); // clear
    delay(2);
}

void main(void) {
    unsigned char code_table[8] = {7,6,5,4,3,2,1,0};  // mapping for 74LS148 (active low)
    unsigned char input;

    lcd_init();
    lcd_cmd(0x80);
    lcd_string("Priority Encoder");

    while(1) {
        input = P1 & 0x07;   // Read A0–A2 from encoder

        lcd_cmd(0xC0);       // second line
        lcd_string("Raw=");
        lcd_number(input);   // show raw binary value (0–7)

        lcd_string(" I=");
        lcd_data(code_table[input] + '0');  // mapped channel

        delay(200);
    }
}
