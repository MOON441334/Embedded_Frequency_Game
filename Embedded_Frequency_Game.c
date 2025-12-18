
#include <avr/io.h>
#include <avr/interrupt.h>
long int P_2,F,P_3;
int P,P_1,i,j,q,x;
int msec,msec1;
int MP1,MP2,M_S,k;
int A,B,C,D,E;
int M,M1,M2,M0;
int LV,LV_0,MP1_LV;
int HZLV,MP1_1,MP1_2;

int num[8] = {0,0x01,0x02,0x04,0x08,0x10,0x20,0x40};

int num1[8] = {0,0,0x5B,0x4F,0x66,0x6D,0x7D};

volatile int RhalfHz[5][8]={{60000,764,681,606,572,510,454,405},
{60000,382,340,303,286,255,227,202},
{60000,191,170,151,143,127,113,101},
{60000,95,85,75,71,63,56,50},
{60000,47,42,37,35,31,28,25}};
ISR(TIMER0_COMP_vect){
	sei();
	++j;
	if (j == 8)
	{
		j = 1;
	}
	if (!((MP1 ==1) || (MP2 == 1)))
	{

		if (M_S == 0)
		{
			msec = 250;
		}
		
		if(k== 3){
			++k;
			PORTG = 0x08;
			PORTC = A;
		}
		
		if(k== 2){
			++k;
			PORTG = 0x04;
			PORTC = B;
		}
		if(k== 1){
			++k;
			if (msec>200){
				PORTG = 0x02;
				PORTC = C;
			}
			else
			PORTC = 0;
		}
		if(k== 0){
			++k;
			if (msec>200){
				PORTG = 0x01;
				PORTC = D;
			}
			else
			PORTC = 0;
		}
		if(k==4)
		k = 0;
		if ((M_S == 1))
		{
			msec1 = 250;
		}
		if (msec1>200)
		{
			PORTA = LV_0;
		}
		else
		PORTA = 0;
		if (msec1 == 400)
		msec1 = 0;
		++msec;
		++msec1;
		if (msec == 400)
		msec = 0;
	}
	if(MP1 == 1){
		PORTA = MP1_LV;
		PORTG = 0x01;
		PORTC = x;
	}
}
ISR(TIMER1_COMPA_vect){
	if (MP2 == 1)
	{
		++P_1;
		if (P_1 ==F)
		{
			PORTB = PORTB ^ 0x10;
			P_1 = 0;
		}
		++P_2;
		if (P_2 ==100000 ){
			PORTG = 0x01;
			PORTC = num1[LV];
			P_2 = 0;
			F = RhalfHz[HZLV][i];
			++i;
			if (i == 9)
			{
				i = 0;
				MP2 = 0;
				TCCR0 = 0x0D;
			}
		}
	}
}

ISR(TIMER2_COMP_vect){
	if (MP1_2 == 2)
	{
		++P_3;
		if(P_3 == 1500){
			MP1_2 = 1;
			P_3 = 0;
		}
	}
}
ISR(TIMER3_COMPA_vect){
	if (MP1_2 < 2)
	{
		++P_1;
		if (P_1 ==F)
		{
			PORTB = PORTB ^ 0x10;
			P_1 = 0;
		}
		++P_2;
		if (P_2 ==100000 ){
			P_2 = 0;
			F = RhalfHz[HZLV][q];
			++MP1_1;
			if (MP1_1 >3)
			{
				MP1_2 = 2;
			}
		}
	}
}
ISR(INT4_vect){
	if (M_S == 1)
	{
		if (M == 2)
		{
			M++;
			D = 0x3F;  //0
			M0 = 1;
			M1 = 0;
			M2 = 0;
		}
		if (M == 1)
		{
			M++;
			D = 0x5B;  //2
			M0 = 0;
			M1 = 0;
			M2 = 1;
		}
		if (M == 0)
		{
			M++;
			D = 0x06;  //1
			M0 = 0;
			M1 = 1;
			M2 = 0;
			
		}
		if (M == 3)
		{
			M = 0;
		}
	}
	if ((M0 == 1) && (M_S == 0))
	{
		
		if (LV == 6)
		{
			LV = 1;
		}
		++LV;
		if (LV == 2)
		{
			LV_0 = 3;
			HZLV = 0;
		}
		if (LV == 3)
		{
			LV_0 = 7;
			HZLV = 1;
		}
		if (LV == 4)
		{
			LV_0 = 15;
			HZLV = 2;
		}
		if (LV == 5)
		{
			LV_0 = 31;
			HZLV = 3;
		}
		if (LV == 6)
		{
			LV_0 = 63;
			HZLV = 4;
		}
	}
	if (MP1 == 1)
	{
		MP1_LV = MP1_LV << 1;
		P_3 = 0;
	}
	if (MP1_LV == 0x80)
	{
		MP1_LV = 0x01;
		P_3 = 0;
	}
}
ISR(INT5_vect){
	if (!(MP1 == 1))
	{
		TCCR1B = 0;
		TCCR3B = 0;
	}
	if ((M1 == 0) && (M2 == 0))
	{
		if (M_S == 0)
		{
			M_S = 1;
		}
		else
		M_S = 0;
		
	}
	if (MP1_2 == 2)
	{
		if (MP1_LV == num[q])
		{
			x = 0x3F;
			TCCR1B = 0;
			TCCR3B = 0;
		}
		else{
			x = 0x76;
		}
		
	}
	if(((M1 == 1)||(M2 == 1)) && ((MP1 == 0)&&(MP2 ==0))){ 			
		MP1 = M1;
		MP2 = M2;
		MP1_1 = 1;
		MP1_2 = 1;
		F = RhalfHz[HZLV][i];
		q = j;
		if (MP1 == 1){
			TCCR3B = 0x0A;
			TCCR2 = 0x0C;
		}
		if (MP2 == 1)
		{
			PORTG = 0x01;
			PORTC = num1[LV];
			TCCR1B = 0x0A;
			TCCR0 = 0;
		}
	}
}
int main(){
	i = 0;
	P_2  = 0;
	j = 1;
	MP1_1 = 0;
	x = 0x40;
	OCR2 = 250;
	DDRG = 0x0F;
	DDRC = 0xFF;
	DDRB = 0x10;
	DDRA = 0xFF;
	TIMSK = 0x92;
	ETIMSK = 0x10;
	TCCR1B = 0;
	TCCR3B = 0;
	OCR1A = 19;
	OCR3A = 19;
	TCCR0 = 0x0D;
	OCR0 = 125;
	DDRE = 0xCF; // 스위치 1,2 활성화
	EIMSK = 0x30; // 스위치 1,2 인터럽트
	EICRB = 0x0A; // 스위치 1,2 falling edge
	sei();
	M_S = 1;
	k = 3;
	A = 0x55;
	B = 0xDE;
	C = 0x3F;
	D = 0x3F;
	LV = 4;
	LV_0 = 15;
	HZLV = 2;
	F = RhalfHz[HZLV][i];
	M = 0;
	M1 = 0;
	M2 = 0;
	M0 = 1;
	MP1_LV = 1;
	P_1 = 0;
	MP1_2 = 1;
	P_3 = 0;
	while(1){
	}
}