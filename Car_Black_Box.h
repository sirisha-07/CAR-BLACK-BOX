

#ifndef CAR_BLACK_BOX_H
#define	CAR_BLACK_BOX_H

void display_dashboard(unsigned char event[], unsigned char speed);
void log_event(char event[], unsigned char speed);
void clear_screen(void); 
unsigned char menu_screen(unsigned char key, unsigned char reset_flag);
unsigned char login_screen(unsigned char key, unsigned char reset_flag);
void view_log(unsigned char key, unsigned char reset_flag);
char clear_log(unsigned char reset_memory);
void download_log(void);
char set_time(unsigned char key, unsigned char reset_time);
char change_password(unsigned char key, unsigned char reset_password);

#endif	/* CAR_BLACK_BOX_H */

