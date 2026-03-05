/*
 Name : S Sirisha
 Date : 20-11-2024
 Description : Car-Black_Box
 */

#include "main.h"
#pragma config WDTE = OFF

extern unsigned char return_time, menu_pos;

static void init_config(void) {
    //write initialization code here
    //Initialize I2C
    init_i2c(100000);
    
    //Initialize RTC
    init_ds1307();
    
    //Initialize ADC
    init_adc();
    
    //Initialize CLCD
    init_clcd();
    
    //Initialize digital_keypad
    init_digital_keypad();
    
    //Initialize timer2
    init_timer2();
    
    //Initialize UART Protocol
    init_uart(9600);
    
    /* Peripheral Interrupt Enable */
    PEIE = 1;
    
    /* Global Interrupt Enable*/
    GIE = 1;


}

void main(void) {
    unsigned char control_flag = DASH_BOARD, reset_flag;
    unsigned char speed = 0, key, gr = 0;
    unsigned char event[3] = "ON", *gear[] = {"GR", "GN", "G1", "G2", "G3", "G4"};
    init_config();
    log_event(event, speed);
    //password is "1010"
    external_eeprom_str_write(0x00,"1010");
    while (1) {
        //write application code here
        speed = read_adc()/10;
        if(speed > 99)
        {
            speed = 99;
        }
        key = read_digital_keypad();
                
        if(key == SW1)
        {
            strcpy(event, "C ");
            log_event(event, speed);
        }
        else if(key == SW2 && gr < 6)
        {
            strcpy(event, gear[gr]);
            gr++;
            log_event(event, speed);
        }
        else if(key == SW3 && gr > 0)
        {
            gr--;
            strcpy(event, gear[gr]);
            log_event(event, speed);
        }
        else if((key == SW4 || key == SW5) && control_flag == DASH_BOARD)
        {
            control_flag = LOGIN;
            clear_screen();
            clcd_print("Enter Password", LINE1(1));
            clcd_write(LINE2(4), INST_MODE);
            clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
            __delay_us(100);
            reset_flag = RESET_PASSWORD;
            TMR2ON = 1;
        }
        else if(key == SW4_LONGPRESS && control_flag == MAIN_MENU)
        {
            switch(menu_pos)
            {
                case 0:
                    control_flag = VIEW_LOG;
                    clear_screen();
                    clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                    clcd_print("   Logs   ",LINE1(0));
                    __delay_us(100);
                    reset_flag = RESET_VIEW_LOG;
                    break;
                case 1:
                    control_flag = CLEAR_LOG;
                    clear_screen();
                    reset_flag = RESET_MEMORY;
                    break;
                case 2:
                    clear_screen();
                    log_event("DL", speed);
                    clcd_print("    Open    ",LINE1(0));
                    clcd_print("   Cutecom   ",LINE2(0));
                    download_log();
                    __delay_ms(2000);
                    control_flag = MAIN_MENU;
                    reset_flag = RESET_MAIN_MENU;
                    break;
                case 3:
                    clear_screen();
                    control_flag = CHANGE_PASSWORD;
                    reset_flag = RESET_CHANGE_PASSWORD;
                    break;
                case 4:
                    clear_screen();
                    log_event("ST", speed);
                    control_flag = SET_TIME;
                    reset_flag = RESET_TIME;
            }         
        }
        
        else if(key == SW4_LONGPRESS && control_flag == VIEW_LOG)
        {
            clear_screen();
            control_flag = MAIN_MENU;
        }
        else if(key == SW4_LONGPRESS && control_flag == CHANGE_PASSWORD)
        {
            clear_screen();
            control_flag = MAIN_MENU;
        }
        else if(key == SW5_LONGPRESS && control_flag == MAIN_MENU)
        {
            clear_screen();
            control_flag = DASH_BOARD;
        }
        
        switch(control_flag)
        {
            case DASH_BOARD:
                display_dashboard(event, speed);
                break;
            case LOGIN:
                switch(login_screen(key, reset_flag))
                {
                    case RETURN_BACK:
                        control_flag = DASH_BOARD;
                        TMR2ON = 0;
                        clear_screen();
                        clcd_write(DISP_ON_AND_CURSOR_OFF,INST_MODE);
                        __delay_us(100);
                        break;
                    case LOGIN_SUCCESS:
                        control_flag = MAIN_MENU;
                        reset_flag = RESET_MAIN_MENU;
                        TMR2ON = 1;
                        clear_screen();
                        clcd_write(DISP_ON_AND_CURSOR_OFF,INST_MODE);
                        __delay_us(100);
                        continue;
                        break;
                }
                break;
            case MAIN_MENU:
                switch(menu_screen(key, reset_flag))
                {
                    case RETURN_BACK: /* login failed */
                        clear_screen();
                        control_flag = DASH_BOARD; /* go back to dashboard */
                        TMR2ON = 0; /* turn off the timer2 */
                        break;

                    case 0: /* return 0, i.e menu_pos is 0 */
                        menu_pos = 0;
                        break;

                    case 1: /* return 1, i.e menu_pos is 1 */
                        menu_pos = 1;
                        break;

                    case 2: /* return 2, i.e menu_pos is 2 */
                        menu_pos = 2;
                        break;

                    case 3: /* return 3, i.e menu_pos is 3 */
                        menu_pos = 3;
                        break;

                    case 4: /* return 4, i.e menu_pos is 4 */
                        menu_pos = 4;
                        break; 
                }
                break;
            case VIEW_LOG:
                view_log(key, reset_flag);
                break;
            case CLEAR_LOG:
                if(clear_log(reset_flag) == TASK_SUCCESS)
                    __delay_ms(1000);
                
                if(reset_flag == RESET_MEMORY)
                    log_event("CL",speed);
                
                clear_screen();
                control_flag = MAIN_MENU;
                reset_flag = RESET_MAIN_MENU;
                break;
                
            case CHANGE_PASSWORD:
                switch(change_password(key,reset_flag))
                {
                    case TASK_SUCCESS:
                        clear_screen();
                        log_event("CP",speed);
                        __delay_us(1000);
                        control_flag = MAIN_MENU;
                        reset_flag = RESET_MAIN_MENU;
                        break;
                    case RETURN_BACK:
                        clear_screen();
                        __delay_us(1000);
                        control_flag = DASH_BOARD;
                        reset_flag = RESET_MAIN_MENU;
                        break;
                }
                break;
                
            case SET_TIME:
                if(set_time(key, reset_flag) == TASK_SUCCESS)
                {
                    control_flag = MAIN_MENU;
                    reset_flag = RESET_MAIN_MENU;
                    clear_screen();
                    continue;
                }
                break;
        }
        reset_flag = RESET_NOTHING;
    }
    return;
}
