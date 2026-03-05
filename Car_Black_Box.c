/* Car black box function definition */

#include "main.h"
#include "string.h"
unsigned char clock_reg[3];
char time[7];  //hh:mm:ss 
char log[11];
int event_count = -1;
char pos = -1;
unsigned char sec, return_time;
unsigned char menu_pos = 0;
unsigned char *menu[] = {"View Log","Clear Log","Download Log","Set Time","Change Password"};
static void get_time()
{
    clock_reg[0] = read_ds1307(HOUR_ADDR); // HH -> BCD 
    clock_reg[1] = read_ds1307(MIN_ADDR); // MM -> BCD 
    clock_reg[2] = read_ds1307(SEC_ADDR); // SS -> BCD
    
    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
    time[1] = (clock_reg[0] & 0x0F) + '0';
    
    // MM 
    time[2] = ((clock_reg[1] >> 4) & 0x07) + '0';
    time[3] = (clock_reg[1] & 0x0F) + '0';
    
    // SS
    time[4] = ((clock_reg[2] >> 4) & 0x07) + '0';
    time[5] = (clock_reg[2] & 0x0F) + '0';
    time[6] = '\0';
}
void display_time(void)
{
    get_time();
    clcd_putch(time[0],LINE2(2));
    clcd_putch(time[1],LINE2(3));
    clcd_putch(':',LINE2(4));
    clcd_putch(time[2],LINE2(5));
    clcd_putch(time[3],LINE2(6));
    clcd_putch(':',LINE2(7));
    clcd_putch(time[4],LINE2(8));
    clcd_putch(time[5],LINE2(9));
}
void display_dashboard(unsigned char event[], unsigned char speed)
{
    clcd_print("TIME     E  SP",LINE1(2));
    //display time
    display_time();
    get_time();
    //display event
    clcd_print(event, LINE2(11));
    
    //display speed
    clcd_putch(speed/10+'0',LINE2(14));
    clcd_putch(speed%10+'0',LINE2(15));
}
void log_event_eeprom()
{
    char addr = 0x05;
    pos++;
    if(pos == 10)
    {
        pos = 0;
    }
    addr = pos*10+5;
    external_eeprom_str_write(addr,log);
        
    if(event_count < 9)
    {
        event_count++;
    }
}

unsigned char login_screen(unsigned char key, unsigned char reset_flag)
{
    static char user_passwd[4];
    static unsigned char i;
    static unsigned char attempt_rem;
    
    if(reset_flag == RESET_PASSWORD)
    {
        user_passwd[0] = '\0';
        user_passwd[1] = '\0';
        user_passwd[2] = '\0';
        user_passwd[3] = '\0';
        i = 0;
        attempt_rem = 3;
        key = ALL_RELEASED;
        //key = 0xFF;
        return_time = 10;
    }
    
    if(return_time == 0)
        return RETURN_BACK;
    if (key == SW4 && i < 4) /*storing new password as 1*/
    {
        user_passwd[i] = '1';
        clcd_putch('*', LINE2(4 + i)); // display star(*)
        i++;
        return_time = 5;
    }
    else if (key == SW5 && i < 4) /* storing new password as 0*/
    {
        user_passwd[i] = '0';
        clcd_putch('*', LINE2(4 + i)); // display star(*)
        i++;
        return_time = 5;
    }
    
    if(i == 4)
    {
        unsigned char spasswd[4];
        for(unsigned char j=0;j<4;j++)
        {
            spasswd[j] = external_eeprom_read(j);
        }
        if(strncmp(user_passwd,spasswd, 4) == 0)
        {
            clear_screen();
            clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
            __delay_us(100);
            clcd_print("Login success",LINE1(0));
            __delay_ms(3000);
            //menu screen
            return LOGIN_SUCCESS;
        }
        else
        {
            attempt_rem--;
            if(attempt_rem == 0)
            {
                clear_screen();
                clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                __delay_us(100);
                clcd_print("You are blocked",LINE1(0));
                clcd_print("Wait for",LINE2(0));
                clcd_print("secs",LINE2(12));
                /* BLOCK SCREEN */
                sec=60;
                while(sec!=0)
                {
                    clcd_putch(sec/10+'0',LINE2(9));
                    clcd_putch(sec%10+'0',LINE2(10));
                }
                
                attempt_rem = 3;
            }
            else
            {
                clear_screen();
                clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                __delay_us(100);
                clcd_print("Wrong password",LINE1(0));
                clcd_print("Attempts left ",LINE2(0));
                clcd_putch(attempt_rem+'0',LINE2(14));
                __delay_ms(2000);
            }
            clear_screen();
            clcd_print("Enter Password", LINE1(1));
            clcd_write(CURSOR_POS,INST_MODE);
            clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
            __delay_us(100);
            i = 0;
            return_time = 10;
        }
    }
    return 0xFF;
    
}

unsigned char menu_screen(unsigned char key, unsigned char reset_flag)
{
    if(return_time == 0)
    {
        return RETURN_BACK;
    }
    if(reset_flag == RESET_MAIN_MENU)
    {
        clear_screen();
        return_time = 15;
        menu_pos = 0;
    }
    if(key == SW4 && menu_pos > 0)
    {
        return_time = 15;
        clear_screen();
        menu_pos--;
    }
    else if(key == SW5 && menu_pos < 4)
    {
        return_time = 15;
        clear_screen();
        menu_pos++;
    }
    if(menu_pos == 4)
    {
        clcd_putch('*',LINE2(0));
        clcd_print(menu[menu_pos-1] ,LINE1(1));
        clcd_print( menu[menu_pos],LINE2(1));
    }
    else
    {
        clcd_putch('*',LINE1(0));
        clcd_print(menu[menu_pos],LINE1(1));
        clcd_print(menu[menu_pos+1],LINE2(1));
    }
    return menu_pos;
    
}

void view_log(unsigned char key, unsigned char reset_flag)
{
    static int view_pos;
    char log[11];
    log[10] = 0;
    int position;
    unsigned char add;
    if(event_count == -1)
    {
        clcd_print("              ",LINE1(0));
        clcd_print("   No Logs   ",LINE2(0));
    }
    else
    {
        if(reset_flag == RESET_VIEW_LOG)
        {
            view_pos = 0;
        }
        if(key == SW4 && view_pos < event_count)
        {
            view_pos++;
            __delay_ms(200);
        }
        else if(key == SW5 && view_pos > 0)
        {
            view_pos--;
            __delay_ms(100);
        }
        position = view_pos;
        for(int i = 0; i < 10; i++)
        {
            add = 5+(position*10)+i;
            log[i] = external_eeprom_read(add);
        }
        clcd_print("# TIME    E  SP",LINE1(0));
        clcd_putch(view_pos+'0',LINE2(0));
         
        //time[6]='\0';
        clcd_putch(log[0], LINE2(2));
        clcd_putch(log[1], LINE2(3));
        clcd_putch(':', LINE2(4));
        clcd_putch(log[2], LINE2(5));
        clcd_putch(log[3], LINE2(6));
        clcd_putch(':', LINE2(7));
        clcd_putch(log[4], LINE2(8));
        clcd_putch(log[5], LINE2(9));

        /* displaying event character */
        clcd_putch(log[6], LINE2(11));
        clcd_putch(log[7],LINE2(12));
        
        /* displaying speed value */
        clcd_putch(log[8], LINE2(14));
        clcd_putch(log[9], LINE2(15));
    }
}

char clear_log(unsigned char reset_flag)
{
    if(reset_flag == RESET_MEMORY)
    {
        event_count = -1;
        pos = -1;
        clcd_print(" Logs Cleared ",LINE1(0));
        clcd_print(" Successfully ",LINE2(0));
        __delay_ms(3000);
        return TASK_SUCCESS;
    }
    return TASK_FAIL;
}

void download_log(void)
{
    int index = -1, position = 0;
    char log[11];
    unsigned char add;
    if(event_count == -1)
    {
        puts("No logs available");
    }
    else
    {
        puts("Logs");
        putchar('\n');
        puts("#    TIME  EV  SP");
        putchar('\n');
        putchar('\r');
        while(index < event_count)
        {
            position = index + 1;
            index++;
            for(int i =0;i < 10;i++)
            {
                add = position * 10 + 5+i;
                log[i] = external_eeprom_read(add);
            }
            /* printing index */
            putchar(index + '0');
            puts("   ");

            /*printing hours value */
            putchar(log[0]);
            putchar(log[1]);
            putchar(':');

            /*printing minute  value */
            putchar(log[2]);
            putchar(log[3]);
            putchar(':');

            /*printing second  value */
            putchar(log[4]);
            putchar(log[5]);
            puts("      ");

            /*printing event  character  */
            putchar(log[6]);
            putchar(log[7]);
            puts("            ");

            /*printing speed value */
            putchar(log[8]);
            putchar(log[9]);
            putchar('\n');
            putchar('\r');
        }
    }
}

char change_password(unsigned char key, unsigned char reset_flag)
{
    static char password[9];
    static int pos, once;
    if(reset_flag == RESET_CHANGE_PASSWORD)
    {
        pos = 0;
        once = 1;
    }
    if(pos < 4 && once)
    {
        once = 0;
        clcd_print("Enter New Passwd",LINE1(0));
        clcd_write(LINE2(0), INST_MODE);
        clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
    }
    else if(pos>=4 && (once==0))
    {
        once = 1;
        clear_screen();
        clcd_print("Re-enter New Pwd", LINE1(0));
        clcd_write(LINE2(0),INST_MODE);
        clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
    }
    if(key == SW4)
    {
        password[pos] = '1';
        clcd_putch('*',LINE2(pos%4));
        pos++;
    }
    else if(key == SW5)
    {
        password[pos] = '0';
        clcd_putch('*',LINE2(pos%4));
        pos++;
    }
    if(pos == 8)
    {
        if(strncmp(password,&password[4],4)==0)
        {
            for(int i=0;i<4;i++)
            {
                external_eeprom_str_write(i, password[i]);
            }
            clear_screen();
            clcd_print(" Password Change",LINE1(0));
            clcd_print(" Successfully ",LINE2(0));
            __delay_ms(3000);
            return LOGIN_SUCCESS;
        }
        else
        {
            clear_screen();
            clcd_print(" Password Change",LINE1(0));
            clcd_print(" Failed ",LINE2(0));
            __delay_ms(3000);
            return LOGIN_SUCCESS;
        }
    }
    return 0x10;
}

char set_time(unsigned char key, unsigned char reset_time)
{
    static unsigned int new_time[3];
    static unsigned int blink_pos;
    static unsigned char wait;
    static unsigned char blink;
    static char t_done = 0;
    char buffer;

    if (reset_time == RESET_TIME)
    {
        get_time(); /* get the time */

        /*Storing values of new time hours */
        new_time[0] = (time[0] & 0x0F) * 10 + (time[1] & 0x0F);

        /*Storing values of new time minute*/
        new_time[1] = (time[2] & 0x0F) * 10 + (time[3] & 0x0F);

        /*Storing values of new time second */
        new_time[2] = (time[4] & 0x0F) * 10 + (time[5] & 0x0F);

        clcd_print("Time (HH:MM:SS)", LINE1(0));

        /* updating the flags */
        blink_pos = 2;
        wait = 0;
        blink = 0;
        t_done = 0;
        key = ALL_RELEASED;
    }

    if (t_done)
        return TASK_FAIL;

    switch (key)
    {
        case SW4: /* incrementing the value */
            new_time[blink_pos]++;
            break;

        case SW5: /* changing the field */
            blink_pos = (blink_pos + 1) % 3;
            break;

        case SW4_LONGPRESS: /* storing the new time */

            get_time(); /* get the time */

            buffer = ((new_time[0] / 10) << 4) | new_time[0] % 10; /*set time fetching from rtc */
            clock_reg[0] = (clock_reg[0] & 0xC0) | buffer; /*assigned fetched time to clock register */
            write_ds1307(HOUR_ADDR, clock_reg[0]); /*storing time in ds1307 */


            buffer = ((new_time[1] / 10) << 4) | new_time[1] % 10; /*set time fetching from rtc */
            clock_reg[1] = (clock_reg[1] & 0x80) | buffer; /*assigned fetched time to clock register */
            write_ds1307(MIN_ADDR, clock_reg[1]); /*storing time in ds1307 */


            buffer = ((new_time[2] / 10) << 4) | new_time[2] % 10; /*set time fetching from rtc */
            clock_reg[2] = (clock_reg[2] & 0x80) | buffer; /*assigned fetched time to clock register */
            write_ds1307(SEC_ADDR, clock_reg[2]); /*storing time in ds1307 */


            clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
            clcd_print("Time changed", LINE1(2));
            clcd_print("Successfully", LINE2(2));

            t_done = 1;
            __delay_ms(1000);
            return TASK_SUCCESS;
    }
    /* conditions for roll over */
    if (new_time[0] > 23)
        new_time[0] = 0;
    if (new_time[1] > 59)
        new_time[1] = 0;
    if (new_time[2] > 59)
        new_time[2] = 0;

    if (wait++ == 1)
    {
        wait = 0;
        blink = !blink;

        /*logic to blink at the current pos*/
        if (blink)
        {
            switch (blink_pos)
            {
                case 0:
                    clcd_print("  ", LINE2(0));
                    __delay_ms(160);
                    break;
                case 1:
                    clcd_print("  ", LINE2(3));
                    __delay_ms(160);
                    break;
                case 2:
                    clcd_print("  ", LINE2(6));
                    __delay_ms(160);
                    break;
            }
        }
    }
    /* Displaying hours field */
    clcd_putch(new_time[0] / 10 + '0', LINE2(0));
    clcd_putch(new_time[0] % 10 + '0', LINE2(1));
    clcd_putch(':', LINE2(2));

    /* Displaying mins field */
    clcd_putch(new_time[1] / 10 + '0', LINE2(3));
    clcd_putch(new_time[1] % 10 + '0', LINE2(4));
    clcd_putch(':', LINE2(5));

    /* Displaying secs field */
    clcd_putch(new_time[2] / 10 + '0', LINE2(6));
    clcd_putch(new_time[2] % 10 + '0', LINE2(7));

    return TASK_FAIL;
}

void log_event(char event[], unsigned char speed)
{
    get_time();
    //time //event //speed
    strncpy(log, time, 6);
    //copy time event and speed to log array (string))
    //"112352ONGN55"
    strncpy(&log[6], event, 2);
    log[8] = speed/10 + '0';
    log[9] = speed%10+'0';
    log[10] = '\0';
    log_event_eeprom();
}

void clear_screen()
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_us(500);
}
