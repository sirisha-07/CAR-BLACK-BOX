/* 
 * File:   main.h
 * Author: siras
 *
 * Created on 21 October, 2024, 10:04 AM
 */

#ifndef MAIN_H
#define	MAIN_H

#include <xc.h>
#include "adc.h"
#include "clcd.h"
#include "digital_keypad.h"
#include "ds1307.h"
#include "i2c.h"
#include "Car_Black_Box.h"
#include "string.h"
#include "EEPROM.h"
#include "timers.h"
#include "uart.h"

#define DASH_BOARD       0x00
#define LOGIN            0x01
#define MAIN_MENU        0x02
#define VIEW_LOG         0x08
#define CLEAR_LOG        0x0A
#define CHANGE_PASSWORD  0x0B
#define DOWNLOAD_LOG     0x0C
#define SET_TIME         0x0D


#define RESET_PASSWORD          0x10
#define RESET_MAIN_MENU         0x13
#define RESET_NOTHING           0x20
#define RESET_VIEW_LOG          0x15
#define RESET_MEMORY            0x17
#define RESET_CHANGE_PASSWORD   0x19
#define RESET_DOWNLOAD_LOG      0x29
#define RESET_TIME              0x33

#define RETURN_BACK    0x11
#define LOGIN_SUCCESS  0x22
#define TASK_FAIL      0x25
#define TASK_SUCCESS   0x27

#endif	/* MAIN_H */

