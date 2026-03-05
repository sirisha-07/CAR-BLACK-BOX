#include <xc.h>
#include "main.h"
unsigned char external_eeprom_read(unsigned char addr)
{
    unsigned char data;
    
    i2c_start();
    i2c_write(SLAVE_WRITE_EEPROM);
    i2c_write(addr);
    i2c_rep_start();
    i2c_write(SLAVE_READ_EEPROM);
    data = i2c_read(0);
    i2c_stop();
    
    return data;
}

void external_eeprom_byte_write(unsigned char addr, unsigned char data) // SEc_ADDR, data
{
    i2c_start();
    i2c_write(SLAVE_WRITE_EEPROM);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();
}

void external_eeprom_str_write(unsigned char addr, char *data)
{
    while(*data != 0)
    {
        external_eeprom_byte_write(addr, *data);
        data++;
        addr++;
    }
}
