/******************************************************************************
 *
 * Module: UART
 *
 * File Name: uart.c
 *
 * Description: Source file for the UART AVR driver
 *
 * Author: Youssef Sameh
 *
 *******************************************************************************/



#include "uart.h"
#include "avr/io.h" /* To use the UART Registers */
#include "common_macros.h" /* To use the macros like SET_BIT */

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description :
 * Functional responsible for Initialize the UART device by:
 * 1. Setup the Frame format like number of data bits, parity bit type and number of stop bits.
 * 2. Enable the UART.
 * 3. Setup the UART baud rate.
 */
void UART_init(const UART_ConfigType * Config_Ptr)
{

	uint32 baud_rate=0;
	/* U2X = 1 for double transmission speed */
	SET_BIT(UCSRA,U2X);


	/************************** UCSRB Description **************************
	 * RXCIE = 0 Disable USART RX Complete Interrupt Enable
	 * TXCIE = 0 Disable USART Tx Complete Interrupt Enable
	 * UDRIE = 0 Disable USART Data Register Empty Interrupt Enable
	 * RXEN  = 1 Receiver Enable
	 * RXEN  = 1 Transmitter Enable
	 * UCSZ2 = 0 For 8-bit data mode
	 * RXB8 & TXB8 not used for 8-bit data mode
	 ***********************************************************************/
	SET_BIT(UCSRB, TXEN);
	SET_BIT(UCSRB, RXEN);
	/************************** UCSRC Description **************************
	 * URSEL   = 1 The URSEL must be one when writing the UCSRC
	 * UMSEL   = 0 Asynchronous Operation
	 * UPM1:0  = 00 Disable parity bit
	 * USBS    = 0 One stop bit
	 * UCSZ1:0 = 11 For 8-bit data mode
	 * UCPOL   = 0 Used with the Synchronous operation only
	 ***********************************************************************/
	switch (Config_Ptr->parity)
	{
	case NO_PARITY:
		CLEAR_BIT(UCSRC, UPM0);
		CLEAR_BIT(UCSRC, UPM1);
		break;

	case EVEN_PARITY:
		CLEAR_BIT(UCSRC, UPM0);
		SET_BIT(UCSRC, UPM1);
		break;
	case ODD_PARITY:
		SET_BIT(UCSRC, UPM0);
		SET_BIT(UCSRC, UPM1);
	}

	/* stop bit setup */
	switch (Config_Ptr->stop_bit)
	{
	case ONE_STOP_BIT:
		CLEAR_BIT(UCSRC, USBS);
		break;

	case TWO_STOP_BIT:
		SET_BIT(UCSRC, USBS);
		break;
	}

	switch (Config_Ptr->bit_data)
	{
	case FIVE_BIT_DATA:
		CLEAR_BIT(UCSRC, UCSZ0);
		CLEAR_BIT(UCSRC, UCSZ1);
		CLEAR_BIT(UCSRB, UCSZ2);
		break;
	case SIX_BIT_DATA:
		SET_BIT(UCSRC, UCSZ0);
		CLEAR_BIT(UCSRC, UCSZ1);
		CLEAR_BIT(UCSRB, UCSZ2);
		break;
	case SEVEN_BIT_DATA:
		CLEAR_BIT(UCSRC, UCSZ0);
		SET_BIT(UCSRC, UCSZ1);
		CLEAR_BIT(UCSRB, UCSZ2);
		break;
	case EIGHT_BIT_DATA:
		SET_BIT(UCSRC, UCSZ0);
		SET_BIT(UCSRC, UCSZ1);
		CLEAR_BIT(UCSRB, UCSZ2);
		break;
	case NINE_BIT_DATA:
		SET_BIT(UCSRC, UCSZ0);
		SET_BIT(UCSRC, UCSZ1);
		SET_BIT(UCSRB, UCSZ2);
		break;
	}
	switch (Config_Ptr->baud_rate)
	{

	case BAUD_4800:
		baud_rate=4800;
		break;
	case BAUD_9600:
		baud_rate=9600;
		break;
	case BAUD_14400:
		baud_rate=14400;
		break;
	case BAUD_19200:
		baud_rate=19200;
		break;

	case BAUD_115200:
		baud_rate=115200;
		break;
	}
	UBRRL = (uint16)(((F_CPU / (baud_rate * 8UL))) - 1);
}

/*
 * Description :
 * Functional responsible for send byte to another UART device.
 */
void UART_sendByte(const uint8 data)
{
	/*
	 * UDRE flag is set when the Tx buffer (UDR) is empty and ready for
	 * transmitting a new byte so wait until this flag is set to one
	 */
	while(BIT_IS_CLEAR(UCSRA,UDRE)){}

	/*
	 * Put the required data in the UDR register and it also clear the UDRE flag as
	 * the UDR register is not empty now
	 */
	UDR = data;

	/************************* Another Method *************************
	UDR = data;
	while(BIT_IS_CLEAR(UCSRA,TXC)){} // Wait until the transmission is complete TXC = 1
	SET_BIT(UCSRA,TXC); // Clear the TXC flag
	 *******************************************************************/
}

/*
 * Description :
 * Functional responsible for receive byte from another UART device.
 */
uint8 UART_recieveByte(void)
{
	/* RXC flag is set when the UART receive data so wait until this flag is set to one */
	while(BIT_IS_CLEAR(UCSRA,RXC)){}

	/*
	 * Read the received data from the Rx buffer (UDR)
	 * The RXC flag will be cleared after read the data
	 */
	return UDR;
}

/*
 * Description :
 * Send the required string through UART to the other UART device.
 */
void UART_sendString(const uint8 *Str)
{
	uint8 i = 0;

	/* Send the whole string */
	while(Str[i] != '\0')
	{
		UART_sendByte(Str[i]);
		i++;
	}
	/************************* Another Method *************************
	while(*Str != '\0')
	{
		UART_sendByte(*Str);
		Str++;
	}
	 *******************************************************************/
}

/*
 * Description :
 * Receive the required string until the '#' symbol through UART from the other UART device.
 */
void UART_receiveString(uint8 *Str)
{
	uint8 i = 0;

	/* Receive the first byte */
	Str[i] = UART_recieveByte();

	/* Receive the whole string until the '#' */
	while(Str[i] != '#')
	{
		i++;
		Str[i] = UART_recieveByte();
	}

	/* After receiving the whole string plus the '#', replace the '#' with '\0' */
	Str[i] = '\0';
}

/*
 * Description :
 * Non-blocking receive function. Returns TRUE if data is available, FALSE otherwise.
 * If data is available, it's stored in the pointer location.
 */
boolean UART_recieveByteNonBlocking(uint8 *data)
{
    /* Check if data is available without waiting */
    if(BIT_IS_SET(UCSRA, RXC))
    {
        *data = UDR;  /* Read the data (this clears RXC flag) */
        return TRUE;
    }
    return FALSE;
}
