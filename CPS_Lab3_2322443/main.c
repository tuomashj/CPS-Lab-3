/*
* CPS_Lab3_2322443.c
*
* Created: 02/12/2026 8.56.32
* Author : tuoma
*/
#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>

// Timer1: 16 MHz / 1024 = 15625 Hz
// Cycle = 2.0 s: LED on for 0.2 s, off for 1.8 s
#define T_CYCLE_TICKS   31250UL   // 2.0 s
#define T_LED_ON_TICKS   3125UL   // 0.2 s

static void power_save_init(void)
{
	ADCSRA = 0;                    // ADC off
	DIDR0  = 0x3F;                 // disable digital input buffers on ADC pins
	ACSR  |= (1 << ACD);           // analog comparator off

	PRR0 = (1 << PRTWI0) | (1 << PRTIM2) | (1 << PRTIM0) |
	(1 << PRSPI0) | (1 << PRUSART0) | (1 << PRUSART1) |
	(1 << PRADC);
	PRR1 = (1 << PRTWI1) | (1 << PRPTC)  | (1 << PRTIM4) |
	(1 << PRSPI1) | (1 << PRTIM3);
}

static void gpio_init(void)
{
	DDRD  |= (1 << PD2);
	PORTD |= (1 << PD2);
}

static void timer1_init(void)
{
	TCCR1A = 0;
	TCCR1B = (1 << WGM12);                     // CTC mode, TOP = OCR1A
	OCR1A  = T_CYCLE_TICKS - 1;                // 2.0 s period
	OCR1B  = T_LED_ON_TICKS - 1;               // LED off after 0.2 s
	TCNT1  = 0;
	TIMSK1 = (1 << OCIE1A) | (1 << OCIE1B);
	TCCR1B |= (1 << CS12) | (1 << CS10);       // prescaler 1024, start timer
}

// 0.2 s elapsed -> LED off
ISR(TIMER1_COMPB_vect)
{
	PORTD &= ~(1 << PD2);
}

// 2.0 s elapsed (1.8 s after LED off) -> LED on, new cycle
ISR(TIMER1_COMPA_vect)
{
	PORTD |= (1 << PD2);
}

int main(void)
{
	gpio_init();
	power_save_init();
	timer1_init();

	set_sleep_mode(SLEEP_MODE_IDLE);   // Idle: Timer1 keeps running
	sei();

	for (;;)
	{
		sleep_mode();
	}
}

