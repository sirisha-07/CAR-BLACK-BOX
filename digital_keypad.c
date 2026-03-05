#include <xc.h>
#include "digital_keypad.h"

void init_digital_keypad(void)
{
    /* Set Keypad Port as input */
    KEYPAD_PORT_DDR = KEYPAD_PORT_DDR | INPUT_LINES;
}

unsigned char read_digital_keypad()
{
    static unsigned char once, pre_key;
    static unsigned int long_press;
    unsigned char key= KEYPAD_PORT & INPUT_LINES;
    
    if ((key != ALL_RELEASED) && once == 0)
    {
        once = 1;
        long_press = 0;
        pre_key = key;
    }
    else if (key == ALL_RELEASED && once == 1)
    {  
        once = 0;
        if(long_press < 15)
        {
            return pre_key;
        }
    }
    
    if(once == 1 && long_press < 16)
    {
        long_press++;
    }
    else if(once == 1 && long_press == 16 && key == SW4)
    {
        long_press++;
        return SW4_LONGPRESS;
    }
    else if(once == 1 && long_press == 16 && key == SW5)
    {
        long_press++;
        return SW5_LONGPRESS;
    }
    
    return ALL_RELEASED;
}
