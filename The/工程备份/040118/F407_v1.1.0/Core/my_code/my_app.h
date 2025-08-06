#ifndef __MY_APP_H
#define __MY_APP_H


extern int encoder_a_sum, encoder_b_sum, aim_speed_a, aim_speed_b;

extern volatile float speed_a, speed_b;


extern int step_move;
extern int temp_target1_x, temp_target1_y, temp_target2_x, temp_target2_y;
extern float x ;
extern float y ;


extern int flag_uart6_y, flag_uart3_x;

extern int initialized ;
extern float angle_step ; // 将1/4圆分为10小段
extern float current_angle;
extern int segment ; // 当前1/4圆段(0-3)



extern int target_center_x, target_center_y;
extern int laser_x, laser_y;
extern int tracking_active ; 


extern int move_x;
extern int move_y;
extern float total_error;
extern uint8_t entered_once;


// extern float total_move_x;
// extern float total_move_y;

void main_key(void);

void draw_circular(float r);

void my_trace_point(int target_x, int target_y);

void draw_triangle(float triangle_side_length);

void draw_custom_shape(void) ;

void tracking_loop_1(void);



void laser_control(int mode);

void init_tracking_system(void);
void update_laser_position(int current_x, int current_y,int current_length_x);
void tracking_loop(void) ;

void tracking_mid_point(void);

void stop_tracking(void) ;


pid_extern(x_pid);
pid_extern(y_pid);



//void tarce_point(int target_x,int target_y);
//void draw_line(int x1, int y1, int x2, int y2);
//void draw_rectangle(int x, int y, int width, int height);

//void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3);
#endif
