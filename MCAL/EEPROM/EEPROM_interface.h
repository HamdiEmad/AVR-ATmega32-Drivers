/*
 * EEPROM_interface.h
 *
 *  Created on: Dec 11, 2026
 *      Author: Hamdi
 */

#ifndef MCAL_EEPROM_EEPROM_INTERFACE_H_
#define MCAL_EEPROM_EEPROM_INTERFACE_H_

typedef enum {
    EEPROM_OK,
    EEPROM_NOK,
    EEPROM_NULLPTR,
    EEPROM_TIMEOUT,
    EEPROM_OVERSIZE,
    EEPROM_INVALID_ADDRESS
} EEPROM_errorStatus;

EEPROM_errorStatus EEPROM_enumWriteByte(uint16 address, uint8 data);
EEPROM_errorStatus EEPROM_enumReadByte(uint16 address, uint8 *data);
EEPROM_errorStatus EEPROM_enumWriteBufferSynch(uint16 startAddress,const uint8 *dataBuffer, uint16 bufferSize);
EEPROM_errorStatus EEPROM_enumReadBufferSynch(uint16 startAddress, uint8 *readData, uint16 bufferSize);
EEPROM_errorStatus EEPROM_enumWriteBufferAsynch(uint16 startAddress,const uint8 *dataBuffer, uint16 bufferSize, void (*noti_func)(void));
EEPROM_errorStatus EEPROM_enumReadBufferAsynch(uint16 startAddress, uint8 *readData, uint16 bufferSize, void (*noti_func)(void));


#endif /* MCAL_EEPROM_EEPROM_INTERFACE_H_ */
