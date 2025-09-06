#include <REG51.H>

sbit LED = P2^0;
void __delay_1s() {
	int i,j;
	for(i=0;i<300;i++) {
		for(j=0;j<255;j++) { // delay = inner * outer * 13 us = 300 * 255 *13 = approx 1 sec
			; //do nothing
		}
	}
}
void main() {
	
	while(1) {
		LED = 0;
		__delay_1s();
		LED = 1;
		__delay_1s();
		
	}
}