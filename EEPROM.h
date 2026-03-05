
#ifndef EEPROM_H
#define	EEPROM_H

#define SLAVE_WRITE_EEPROM             0b10100000 // 0xA0
#define SLAVE_READ_EEPROM              0b10100001 // 0xA1

#define SEC_ADDR                0x00
#define MIN_ADDR                0x01
#define HOUR_ADDR               0x02



unsigned char external_eeprom_read(unsigned char addr);
void external_eeprom_byte_write(unsigned char addr, unsigned char data);
void external_eeprom_str_write(unsigned char addr, char *data);

#endif	/* EEPROM_H */


