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



// 全局变量用于存储目标位置和当前误差
extern int target_center_x, target_center_y;
extern int laser_x, laser_y ;
extern int tracking_active;  // 跟踪激活标志

void main_menu(void);

void draw_circular(float r);

void my_trace_point(int target_x, int target_y);

void draw_triangle(float triangle_side_length);

void draw_custom_shape(void) ;


void update_target_position(int center_x, int center_y);


void update_laser_position(int current_x, int current_y);






//void tarce_point(int target_x,int target_y);
//void draw_line(int x1, int y1, int x2, int y2);
//void draw_rectangle(int x, int y, int width, int height);

//void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3);
#endif
