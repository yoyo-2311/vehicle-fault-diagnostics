/******************************************************************************
 *
 * File Name: main.c
 *
 * Description: Application layer for Control ECU
 *
 * Author: Youssef Sameh
 *
 *******************************************************************************/

#include "lm35_sensor.h"
#include "dc_motor.h"
#include "external_eeprom.h"
#include "ultrasonic.h"
#include "twi.h"
#include "std_types.h"
#include "uart.h"
#include "push_button.h"
#include <avr/io.h>
#include <util/delay.h>

/* ====================== ERROR CODES ====================== */
#define P001_ACCIDENT_MIGHT_HAPPENED  0x01
#define P002_ENGINE_HIGH_TEMPERATURE  0x02

/* ====================== EEPROM ADDRESSES ====================== */
#define P001_ADDRESS  0x0001
#define P002_ADDRESS  0x0002

/* ====================== GLOBAL VARIABLES ====================== */
uint8 distance = 0;
uint8 temp = 0;
uint8 win1 = 0;
uint8 win2 = 0;
uint8 command = 0;
uint8 monitoring_flag = 0;
uint8 p001_occurred = 0;
uint8 p002_occurred = 0;
uint8 fault1 = 0;
uint8 fault2 = 0;

/* ============================================================
 * Function: UltraSonic_Handle
 * ============================================================ */
void UltraSonic_Handle(void)
{
	distance = Ultrasonic_readDistance();

	if(distance < 10 && !p001_occurred)
	{
		EEPROM_writeByte(P001_ADDRESS, P001_ACCIDENT_MIGHT_HAPPENED);
		_delay_ms(20);
		p001_occurred = 1;
	}
}

/* ============================================================
 * Function: Temperature_Handle
 * ============================================================ */
void Temperature_Handle(void)
{
	temp = LM35_getTemperature();

	if(temp > 90 && !p002_occurred)
	{
		EEPROM_writeByte(P002_ADDRESS, P002_ENGINE_HIGH_TEMPERATURE);
		_delay_ms(20);
		p002_occurred = 1;
	}
}

/* ============================================================
 * Function: HandleMotors
 * ============================================================ */
void HandleMotors(void)
{
	uint8 speed = 80;  /* percentage speed 0–100 */

	/* Convert percentage to 0–255 PWM duty cycle */
	uint8 pwm_value = (uint8)((speed * 255UL) / 100UL);

	/* -------- Window 1 Control -------- */
	if(BUTTON_getState(BUTTON1) == LOGIC_HIGH)
	{
		DcMotor_Rotate(MOTOR_A, CW, pwm_value); /* Open Window 1 */
		win1 = 1;
	}
	else if(BUTTON_getState(BUTTON2) == LOGIC_HIGH)
	{
		DcMotor_Rotate(MOTOR_A, CCW, pwm_value); /* Close Window 1 */
		win1 = 0;
	}
	else
	{
		DcMotor_Rotate(MOTOR_A, STOP, 0);
	}

	/* -------- Window 2 Control -------- */
	if(BUTTON_getState(BUTTON3) == LOGIC_HIGH)
	{
		DcMotor_Rotate(MOTOR_B, CW, pwm_value); /* Open Window 2 */
		win2 = 1;
	}
	else if(BUTTON_getState(BUTTON4) == LOGIC_HIGH)
	{
		DcMotor_Rotate(MOTOR_B, CCW, pwm_value); /* Close Window 2 */
		win2 = 0;
	}
	else
	{
		DcMotor_Rotate(MOTOR_B, STOP, 0);
	}
}

/* ============================================================
 * Function: uart_receive_command_nonblocking
 * ============================================================ */
uint8 uart_receive_command_nonblocking(uint8 *cmd)
{
	return UART_recieveByteNonBlocking(cmd);
}

/* ============================================================
 * Function: main
 * ============================================================ */
int main(void)
{
	SREG |= (1 << 7); /* Enable Global Interrupts */

	/* ---------- Init all peripherals ---------- */
	TWI_ConfigType twi_config = {0x01, TWI_PRESCALER_1};
	TWI_init(&twi_config);

	UART_ConfigType uart_config = {EIGHT_BIT_DATA, NO_PARITY, ONE_STOP_BIT, BAUD_9600};
	UART_init(&uart_config);

	LM35_init();
	Ultrasonic_init();
	DcMotor_Init();
	BUTTON_init();

	while(1)
	{
		/* ---------- UART Commands ---------- */
		if(uart_receive_command_nonblocking(&command))
		{
			switch(command)
			{
			case 1:
				monitoring_flag = 1;
				p001_occurred = 0;
				p002_occurred = 0;
				break;

			case 2:
				UART_sendByte(temp);
				UART_sendByte(distance);
				UART_sendByte(win1);
				UART_sendByte(win2);
				break;

			case 3:
				if(EEPROM_readByte(P001_ADDRESS, &fault1) != SUCCESS)
				{
				    UART_sendString("EEPROM read P001 FAIL\r\n");
				    fault1 = 0xFF;
				}
				else { UART_sendString("EEPROM read P001 OK\r\n"); }

				_delay_ms(10);

				if(EEPROM_readByte(P002_ADDRESS, &fault2) != SUCCESS)
				{
				    UART_sendString("EEPROM read P002 FAIL\r\n");
				    fault2 = 0xFF;
				}
				else { UART_sendString("EEPROM read P002 OK\r\n"); }

				_delay_ms(10);

				UART_sendString("faults: ");
				UART_sendByte(fault1);
				UART_sendByte(fault2);
				UART_sendString("\r\n");

				break;

			case 4:
				monitoring_flag = 0;
				break;

			default:
				break;
			}
		}

		/* ---------- Monitoring ---------- */
		if(monitoring_flag)
		{
			UltraSonic_Handle();
			Temperature_Handle();
			HandleMotors();
		}

		_delay_ms(50);
	}
}
