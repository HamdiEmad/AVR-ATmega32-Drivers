/*
 * EEPROM_private.h
 *
 *  Created on: Dec 11, 2026
 *      Author: Hamdi
 */

#ifndef MCAL_EEPROM_EEPROM_PRIVATE_H_
#define MCAL_EEPROM_EEPROM_PRIVATE_H_

// EEPROM Address Registers
#define EEAR *((volatile uint16*)0x3E)
#define EEARH *((volatile uint8*)0x3F)
#define EEARL *((volatile uint8*)0x3E)

// EEPROM Data Register
#define EEDR *((volatile uint8*)0x3D)

// EEPROM Control Register
#define EECR *((volatile uint8*)0x3C)

#define EERIE 3
#define EEMWE 2
#define EEWE 1
#define EERE 0

// EEPROM Adress macros
#define EEPROM_ADDRESS_MASK 0x3FF
#define EEPROM_MAX_ADDRESS 0x03FF
#define EEPROM_MAX_SIZE 1024U


#endif /* MCAL_EEPROM_EEPROM_PRIVATE_H_ */
