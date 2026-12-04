/*
 * SPI_private.h
 *
 *  Created on: Dec 4, 2026
 *      Author: Hamdi
 */

#ifndef MCAL_SPI_SPI_PRIVATE_H_
#define MCAL_SPI_SPI_PRIVATE_H_

// SPCR Register
#define SPCR *((volatile uint8 *)0x2D)

// SPI Control Register Bits
#define SPIE 7
#define SPE 6
#define DORD 5
#define MSTR 4
#define CPOL 3
#define CPHA 2
#define SPR1 1
#define SPR0 0

// SPSR Register
#define SPSR *((volatile uint8 *)0x2E)

// SPI Status Register Bits
#define SPIF 7
#define WCOL 6
#define SPI2X 0

// SPDR Register
#define SPDR *((volatile uint8 *)0x2F)

#endif /* MCAL_SPI_SPI_PRIVATE_H_ */