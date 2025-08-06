#ifndef __MY_APP_H
#define __MY_APP_H





extern int step_move;
extern int temp_target1_x, temp_target1_y, temp_target2_x, temp_target2_y;
extern float x ;
extern float y ;


extern int flag_uart3_x;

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





extern float yaw_k;
	
void tracking_loop_true_mpu(void);

// extern float total_move_x;
// extern float total_move_y;

void main_key(void);

void draw_circular(float r);

void my_trace_point(int target_x, int target_y);

void draw_triangle(float triangle_side_length);

void draw_custom_shape(void) ;

void tracking_loop_1(void);


extern int x_current_position;  // 当前x轴绝对位置(脉冲数)
extern int x_target_position ;   // x轴目标绝对位置
extern int x_max_speed ;
extern 	int move_increment;   
void move_to_position(int target_pos) ;


void laser_control(int mode);

bool M0_read(void);


void init_tracking_system(void);
void update_laser_position(int current_x, int current_y,int current_length_x);
void tracking_loop(void) ;

void tracking_mid_point(void);
void tracking_loop_true(void);


void stop_tracking(void) ;
int get_yaw_compensation(float current_yaw_angle);

pid_extern(x_pid);
pid_extern(y_pid);

extern int comp_theta;
extern int line_cnt;
extern float k_theta;


//void tarce_point(int target_x,int target_y);
//void draw_line(int x1, int y1, int x2, int y2);
//void draw_rectangle(int x, int y, int width, int height);

//void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3);
#endif
