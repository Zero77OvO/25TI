#include "my_common_headers.h"

#define PI 3.14
// #define cos 99
// #define sin 6

#define default_speed_x 5
#define default_speed_y 5

int flag_uart6_y, flag_uart3_x = 0;

int temp_target1_x, temp_target1_y, temp_target2_x, temp_target2_y;

uint8_t uart3_receive[4];

// 1 push  2 right 3 left 4 down 5 up

void main_key(void)
{
    if (key[3].single_flag)
    {


        choice_topic = 1;
        //			Emm_V50_Pos_Control(&huart6, 1, 10, 1000);

        key[3].single_flag = 0;
    }

    if (key[4].single_flag)
    {


        choice_topic = 0;
        //			Emm_V50_Pos_Control(&huart6, 0, 10, 1000);

        key[4].single_flag = 0;
    }

    // 上
    if (key[1].single_flag)
    {


        //        Emm_V50_Pos_Control(&huart3, 0, 10 , 2000);
        //        HAL_Delay(10);
        //        Emm_V50_Pos_Control(&huart6, 0, 10 , 2000);
        //        HAL_Delay(10);

        choice_topic = 2;

        
        key[1].single_flag = 0;
    }

    // 下
    if (key[2].single_flag)
    {

        //        Emm_V50_Pos_Control(&huart3, 1, 10 , 2000);
        //        HAL_Delay(10);
        //        Emm_V50_Pos_Control(&huart6, 1, 10 , 2000);
        //        HAL_Delay(10);
        choice_topic = 3;

       
        key[2].single_flag = 0;
    }
    //按下
    if (key[0].single_flag)
    {
        // Emm_V50_Pos_Control(&huart3, 1, default_speed_x, 3000);
        // HAL_Delay(10);
        // Emm_V50_Pos_Control(&huart6, 1, default_speed_y, 0);
        
        choice_topic = 4;

        key[0].single_flag = 0;
    }
}





pid_create(x_pid,
           5,     // p
           0, // i
           0,     // d
           0,     // dynamic
           30,     // 积分分离
           50,    // 积分限幅
           100    // 输出限幅
);

pid_create(y_pid,
           5,     // p
           0, // i
           0,     // d
           0,     // dynamic
           30,     // 积分分离
           50,    // 积分限幅
           100    // 输出限幅
);

int laser_x = 0, laser_y = 0;
int tracking_active = 0;

int move_x;
int move_y;

float total_error = 0;

int max_step;

int deadzone = 2;


void laser_control(int mode){

    if(mode==1){HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_SET);}
    else{HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_RESET);}

}

void init_tracking_system() { tracking_active = 1; }

void update_laser_position(int current_x, int current_y)
{

    laser_x = current_x;
    laser_y = current_y;
}
// void stop_tracking() {tracking_active = 0; HAL_UART_Transmit(&huart6, (uint8_t *)1, strlen(1), HAL_MAX_DELAY);}
void stop_tracking() { tracking_active = 0; }



int target_center_x = 224+10 , target_center_y = 224;



int constrain(int value, int min, int max)
{
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

int entered_once_x = 1;
int entered_once_y = 1;



//标定坐标 y锁死 转弯 巡线按角速度补偿

//第二题锁头 pid还可以优

void tracking_loop()
{
    if (!tracking_active)
        return;

    // 更新PID目标值和当前值
    x_pid.aim = (float)target_center_x;
    x_pid.current = (float)laser_x;
    y_pid.aim = (float)target_center_y;
    y_pid.current = (float)laser_y;

    // 计算PID输出
    PID_position(&x_pid);
    PID_position(&y_pid);

    // 获取原始输出
    move_x = x_pid.output;
    move_y = y_pid.output;


    if (fabs(x_pid.error) < 30 && entered_once_x==1) 
    {
        // 中距离平衡模式
        entered_once_x = 0;
        PID_init(&x_pid);   
        x_pid.p = 2;
        x_pid.i = 0.00;
        x_pid.d = 1.2;
        x_pid.out_limit = 60; 
        PID_position(&x_pid);
        move_x = (int)x_pid.output;       
    }

    if (fabs(y_pid.error) < 30 && entered_once_y==1) 
    {
        // 中距离平衡模式
        entered_once_y = 0;
        PID_init(&y_pid);   
        y_pid.p = 2;
        y_pid.i = 0.00;
        y_pid.d = 1.2;
        y_pid.out_limit = 60; 
        PID_position(&y_pid);
        move_y = (int)y_pid.output;       
    }

    // 死区处理和运动控制
    if (fabs(x_pid.error) > deadzone || fabs(y_pid.error) > deadzone)
    {
        // 输出限幅
        move_x = constrain(move_x, -x_pid.out_limit, x_pid.out_limit);
        move_y = constrain(move_y, -y_pid.out_limit, y_pid.out_limit);

        // 确保最小运动量（当误差足够大但输出为0时）
        if (fabs(x_pid.error) > deadzone && move_x == 0) {
            move_x = (x_pid.error > 0) ? 1 : -1;
        }
        if (fabs(y_pid.error) > deadzone && move_y == 0) {
            move_y = (y_pid.error > 0) ? 1 : -1;
        }

        // 执行运动
        point_to_point(move_x, move_y);

    }


//			if(entered_once_x ==0&&entered_once_y == 0&&( x_pid.error<5 && y_pid.error<5 )){

//					//画点然后常亮灯

//					// draw_point()

//					choice_topic=99; //变量初始化
//			}

}






#define INTEGRAL_MAX 50


float kp_x = 5;
float ki_x = 0.002;
float kd_x = 0;

float kp_y = 5;
float ki_y = 0.002;
float kd_y = 0;

static int last_error_x = 0, last_error_y = 0;
static float integral_x = 0, integral_y = 0;


int error_x = 0, error_y = 0;
float p_x = 0, p_y = 0;
float i_x = 0, i_y = 0;
float d_x = 0, d_y = 0;

int max_step_x=0;
int max_step_y=0;



float k_gyro = 0.2f;    // 角速度补偿比例
// float k_accel = 0.05f;  // 角加速度补偿比例

// 补偿值（单位应保持一致，如都为控制脉冲）
float compensate_x ;
float compensate_y ;

// 综合控制信号
float final_output_x ;
float final_output_y ;

// 控制信号转换为步数或PWM
int step_x ;
int step_y ;



//前馈补偿
void tracking_mid_point()
{
    if (!tracking_active)
        return;

    error_x = target_center_x - laser_x;
    error_y = target_center_y - laser_y;

    total_error = sqrt(error_x * error_x + error_y * error_y);

    // 定时器参数
    if (error_x > 30)
    {
        kp_x = 5;    // 响应快，推动大
        ki_x = 0.00; // 减小积分，防止太多累积
        kd_x = 4;
        max_step_x = 80;
    }
    else if (error_x > 10)
    {
        kp_x = 3;     // 响应快，推动大
        ki_x = 0.002; // 减小积分，防止太多累积
        kd_x = 2;
        max_step_x = 40;
    }
    else
    {
        kp_x = 1;
        ki_x = 0.1;
        kd_x = 4;
        max_step_x = 40;
    }

    // 定时器参数
    if (error_y > 30)
    {
        kp_y = 5;    // 响应快，推动大
        ki_y = 0.00; // 减小积分，防止太多累积
        kd_y = 4;
        max_step_y = 80;
    }
    else if (error_y > 10)
    {
        kp_y = 3;     // 响应快，推动大
        ki_y = 0.002; // 减小积分，防止太多累积
        kd_y = 2;
        max_step_y = 40;
    }
    else
    {
        kp_y = 1;
        ki_y = 0.1;
        kd_y = 4;
        max_step_y = 40;
    }





    p_x = error_x * kp_x;
    p_y = error_y * kp_y;

    integral_x += error_x;
    integral_y += error_y;

    i_x = integral_x * ki_x;
    i_y = integral_y * ki_y;

    if (i_x > INTEGRAL_MAX)
        i_x = INTEGRAL_MAX;
    if (i_x < -INTEGRAL_MAX)
        i_x = -INTEGRAL_MAX;

    if (i_y > INTEGRAL_MAX)
        i_y = INTEGRAL_MAX;
    if (i_y < -INTEGRAL_MAX)
        i_y = -INTEGRAL_MAX;

    d_x = (error_x - last_error_x) * kd_x;
    d_y = (error_y - last_error_y) * kd_y;

    move_x = (int)(p_x + i_x + d_x);

    move_y = (int)(p_y + i_y + d_y);

    if (fabs(move_x) > deadzone || fabs(move_y) > deadzone)
    {
        // 每步最大值限幅

        if (move_x > max_step)
            move_x = max_step;
        else if (move_x < -max_step)
            move_x = -max_step;

        if (move_y > max_step)
            move_y = max_step;
        else if (move_y < -max_step)
            move_y = -max_step;

        // 确保至少移动1个步长（如果误差足够大）
        if (fabs(error_x) > deadzone && move_x == 0)
        {
            move_x = (error_x > 0) ? 1 : -1;
        }
        if (fabs(error_y) > deadzone && move_y == 0)
        {
            move_y = (error_y > 0) ? 1 : -1;
        }

        last_error_x = error_x;
        last_error_y = error_y;






        k_gyro = 0.0f;    // 角速度补偿比例
        // k_accel = 0.05f;  // 角加速度补偿比例

        // 补偿值（单位应保持一致，如都为控制脉冲）
        compensate_x = -k_gyro * angle_z;
        compensate_y = -k_gyro * angle_z;

        // 综合控制信号
        final_output_x = move_x + compensate_x;
        final_output_y = move_y + compensate_y;

        // 控制信号转换为步数或PWM
        step_x = (int)(final_output_x);
        step_y = (int)(final_output_y);







        point_to_point(step_x, step_y);
        // stop_tracking();

        // laser_x += move_x;
        // laser_y += move_y;


    }
    // else {

    //     integral_x = 0;
    //     integral_y = 0;
    // }
}
//串级1 外环位置环 内环是角速度环/角度环 这样有可行性吗  优先角度，若系统抗高频噪声能力较强，就不用再考虑角速度
//串级2 外环位置环，中环角度，内环角速度 xxxxxxxxxxxxxxxxx
//串并 串级为 内环角速度，外环角度，并上位置环 xxxxxxxxxxxxxxx


//前馈，直线时补偿速度，四条线段分别补偿
//前馈，转弯时补偿角度，需不需要滤波，系数待定






float kp_ang = 8, ki_ang = 0.01, kd_ang = 0;

// 误差积分器

float ang_integral_pitch = 0, ang_integral_roll = 0;



float last_ang_error_pitch = 0, last_ang_error_roll = 0;


int motor_step_x = 0, motor_step_y = 0;




// void tracking_stabilized()
// {
//     if (!tracking_active)
//         return;

//     // 1️⃣ 外环：位置 PID ——输出目标 pitch/roll 补偿角度
//     error_x = target_center_x - laser_x;
//     error_y = target_center_y - laser_y;

//     total_error = sqrt(error_x * error_x + error_y * error_y);

//     // 定时器参数
//     if (error_x > 30)
//     {
//         kp_x = 5;    // 响应快，推动大
//         ki_x = 0.00; // 减小积分，防止太多累积
//         kd_x = 4;
//         max_step_x = 80;
//     }
//     else if (error_x > 10)
//     {
//         kp_x = 3;     // 响应快，推动大
//         ki_x = 0.002; // 减小积分，防止太多累积
//         kd_x = 2;
//         max_step_x = 40;
//     }
//     else
//     {
//         kp_x = 1;
//         ki_x = 0.1;
//         kd_x = 4;
//         max_step_x = 40;
//     }

//     // 定时器参数
//     if (error_y > 30)
//     {
//         kp_y = 5;    // 响应快，推动大
//         ki_y = 0.00; // 减小积分，防止太多累积
//         kd_y = 4;
//         max_step_y = 80;
//     }
//     else if (error_y > 10)
//     {
//         kp_y = 3;     // 响应快，推动大
//         ki_y = 0.002; // 减小积分，防止太多累积
//         kd_y = 2;
//         max_step_y = 40;
//     }
//     else
//     {
//         kp_y = 1;
//         ki_y = 0.1;
//         kd_y = 4;
//         max_step_y = 40;
//     }





//     p_x = error_x * kp_x;
//     p_y = error_y * kp_y;

//     integral_x += error_x;
//     integral_y += error_y;

//     i_x = integral_x * ki_x;
//     i_y = integral_y * ki_y;

//     if (i_x > INTEGRAL_MAX)
//         i_x = INTEGRAL_MAX;
//     if (i_x < -INTEGRAL_MAX)
//         i_x = -INTEGRAL_MAX;

//     if (i_y > INTEGRAL_MAX)
//         i_y = INTEGRAL_MAX;
//     if (i_y < -INTEGRAL_MAX)
//         i_y = -INTEGRAL_MAX;

//     d_x = (error_x - last_error_x) * kd_x;
//     d_y = (error_y - last_error_y) * kd_y;

//     move_x = (int)(p_x + i_x + d_x);

//     move_y = (int)(p_y + i_y + d_y);

//     if (fabs(move_x) > deadzone || fabs(move_y) > deadzone)
//     {
//         // 每步最大值限幅

//         if (move_x > max_step)
//             move_x = max_step;
//         else if (move_x < -max_step)
//             move_x = -max_step;

//         if (move_y > max_step)
//             move_y = max_step;
//         else if (move_y < -max_step)
//             move_y = -max_step;

//         // 确保至少移动1个步长（如果误差足够大）
//         if (fabs(error_x) > deadzone && move_x == 0)
//         {
//             move_x = (error_x > 0) ? 1 : -1;
//         }
//         if (fabs(error_y) > deadzone && move_y == 0)
//         {
//             move_y = (error_y > 0) ? 1 : -1;
//         }

//         last_error_x = error_x;
//         last_error_y = error_y;

//     }

//     // Trans[0] = eulerAngle.pitch;
//     // Trans[1] = eulerAngle.roll;
//     // Trans[2] = eulerAngle.yaw;


//     // 2️⃣ 内环：角度 PID ——控制步进电机补偿偏移
//     float error_pitch = target_pitch - Trans[0];  // IMU解算出的实际pitch
//     float error_roll  = target_roll  - Trans[1];

//     ang_integral_pitch += error_pitch;
//     ang_integral_roll  += error_roll;

//     float d_ang_pitch = error_pitch - last_ang_error_pitch;
//     float d_ang_roll  = error_roll  - last_ang_error_roll;

//     motor_step_y = kp_ang * error_pitch + ki_ang * ang_integral_pitch + kd_ang * d_ang_pitch;
//     motor_step_x = kp_ang * error_roll  + ki_ang * ang_integral_roll  + kd_ang * d_ang_roll;

//     last_ang_error_pitch = error_pitch;
//     last_ang_error_roll  = error_roll;

//     // 最小死区防抖
//     if (fabs(motor_step_x) < deadzone) motor_step_x = 0;
//     if (fabs(motor_step_y) < deadzone) motor_step_y = 0;


//     // 限幅
//     if (motor_step_x > max_step) motor_step_x = max_step;
//     if (motor_step_x < -max_step) motor_step_x = -max_step;
//     if (motor_step_y > max_step) motor_step_y = max_step;
//     if (motor_step_y < -max_step) motor_step_y = -max_step;




//     // ✅ 控制执行
//     point_to_point(motor_step_x, motor_step_y);

// }
































// int move_flag = 1;

// int flag_uart6_y, flag_uart3_x = 0;

// int step_move = 0;

// float x = 0.0;
// float y = 0.0;

// float last_x = 0.0f;
// float last_y = 0.0f;

// int initialized = 0;
// float angle_step = PI / 2 / 100; // 将1/4圆分为10小段
// float current_angle = 0;
// int segment = 0; // 当前1/4圆段(0-3)

// // x1 是往右 y0 是往下

// void draw_circular(float r)
// {

//     if (move_flag == 1)
//     {
//         // 初始化
//         if (step_move == 0 && !initialized)
//         {

//             // Emm_V5_Origin_Set_O(&huart3);
//             // Emm_V5_Origin_Set_O(&huart6);

//             current_angle = 0;
//             segment = 1;
//             initialized = 1;
//             step_move = 1;

//             x = r * cos(current_angle);
//             int dir_x = x > 0 ? 1 : 0;
//             Emm_V50_Pos_Control(&huart3, dir_x, 20, (int)fabs(x));

//             // HAL_Delay(1000);

//             flag_uart3_x = flag_uart6_y = 1;
//         }

//         else if (step_move == 1)
//         {

//             // if(flag_uart3_x && flag_uart6_y) { // 等待上一段完成

//             //     flag_uart3_x = 0;
//             //     flag_uart6_y = 0;

//             x = r * cos(current_angle);
//             y = r * sin(current_angle);
//             // int dir_x = x > 0 ? 1 : 0;
//             // int dir_y = y > 0 ? 0 : 1;
//             // Emm_V50_Pos_Control(&huart3, dir_x, 50, (int)fabs(x));
//             // HAL_Delay(2);
//             // Emm_V50_Pos_Control(&huart6,dir_y , 50, (int)fabs(y));
//             // HAL_Delay(2);

//             float dx = x - last_x;
//             float dy = y - last_y;

//             point_to_point((int)round(dx), (int)round(dy));

//             last_x = x;
//             last_y = y;

//             current_angle += angle_step;

//             // 当前1/4圆完成
//             if (segment == 1)
//                 if (current_angle >= PI / 2)
//                     segment++;

//                 else if (segment == 2)
//                     if (current_angle >= PI * 1.0)
//                         segment++;

//                     else if (segment == 3)
//                         if (current_angle >= PI * 3 / 2)
//                             segment++;

//                         else if (segment == 4)
//                             if (current_angle >= PI * 2.0)
//                                 step_move = 2;

//             // }
//         }

//         else if (step_move == 2)
//         {

//             // if(flag_uart3_x && flag_uart6_y) {

//             //                Emm_V5_Origin_Trigger_Return(&huart3);
//             //                Emm_V5_Origin_Trigger_Return(&huart6);

//             move_flag = 1;
//             step_move = 0;
//             initialized = 0;

//             choice_topic = 1;
//             segment = 1;

//             last_x = 0; // 重置
//             last_y = 0;

//             // }
//         }
//     }
// }

// int triangle_drawn = 0; // 标记三角形是否绘制完成

// void draw_triangle(float triangle_side_length)
// {
//     if (move_flag == 1)
//     {
//         // 初始化
//         if (step_move == 0 && !initialized)
//         {
//             initialized = 1;
//             step_move = 1;
//             triangle_drawn = 0;
//             last_x = 0; // 重置上次位置
//             last_y = 0;
//         }

//         // 绘制三角形
//         else if (step_move == 1)
//         {
//             // 第一边：从(0,0)到(side_length,0)
//             if (!triangle_drawn)
//             {
//                 float dx = triangle_side_length - last_x;
//                 float dy = 0 - last_y;
//                 point_to_point((int)round(dx), (int)round(dy));
//                 last_x = triangle_side_length;
//                 last_y = 0;
//                 triangle_drawn = 1;
//             }
//             // 第二边：到(side_length/2, side_length*sqrt(3)/2)

//             else if (triangle_drawn == 1)
//             {
//                 float target_x = triangle_side_length / 2;
//                 float target_y = triangle_side_length * 0.866f; // sqrt(3)/2 ≈ 0.866
//                 float dx = target_x - last_x;
//                 float dy = target_y - last_y;
//                 point_to_point((int)round(dx), (int)round(dy));
//                 last_x = target_x;
//                 last_y = target_y;
//                 triangle_drawn = 2;
//             }
//             // 第三边：回到原点(0,0)
//             else if (triangle_drawn == 2)
//             {
//                 float dx = 0 - last_x;
//                 float dy = 0 - last_y;
//                 point_to_point((int)round(dx), (int)round(dy));
//                 last_x = 0;
//                 last_y = 0;
//                 step_move = 2; // 绘制完成
//             }
//         }

//         // 完成
//         else if (step_move == 2)
//         {
//             move_flag = 0;
//             step_move = 0;
//             initialized = 0;
//             choice_topic = 1;
//         }
//     }
// }

// #define MAX_CUSTOM_POINTS 10000

// Point custom_points[MAX_CUSTOM_POINTS];
// int custom_point_count = 0;

// #define DEG2RAD (3.14159265f / 180.0f)

// // 初始化五角星（外接圆半径 r）
// void init_star_shape(float r)
// {
//     float angle_deg[] = {-90, 60, 180, -18, 90}; // 先定义五个点的角度（顺时针五角星顶点）
//     int connect_order[] = {0, 1, 2, 3, 4, 0};    // 跳着连接成星形路径

//     for (int i = 0; i < 6; ++i)
//     {
//         float angle_rad = angle_deg[connect_order[i]] * DEG2RAD;
//         custom_points[i].x = r * cos(angle_rad);
//         custom_points[i].y = r * sin(angle_rad);
//     }
//     custom_point_count = 6;
// }

#define INTERPOLATION_STEPS 1

// void init_custom_polygon()
// {
//     Point predefined_points[] = {
//         {433, 250},
//         {133, 616},
//         {-250, 433},
//         {0, 0},
//     };
//     int predefined_count = 4;

//     custom_point_count = 0;

//     for (int i = 0; i < predefined_count; i++)
//     {
//         Point current = predefined_points[i];
//         Point next = predefined_points[(i + 1) % predefined_count]; // 自动闭合

//         // 如果是最后两个点，则跳过插值（直接连接）
//         if (i == predefined_count - 1)
//         {
//             if (custom_point_count < MAX_CUSTOM_POINTS)
//             {
//                 custom_points[custom_point_count++] = current; // 添加当前点
//             }
//             break; // 跳过后续插值
//         }

//         // 正常插值（非最后两个点时）
//         for (int j = 0; j <= INTERPOLATION_STEPS; j++)
//         {
//             float t = (float)j / INTERPOLATION_STEPS;
//             float x = current.x + t * (next.x - current.x);
//             float y = current.y + t * (next.y - current.y);

//             // 去重检查（避免连续相同点）
//             if (custom_point_count == 0 ||
//                 x != custom_points[custom_point_count - 1].x ||
//                 y != custom_points[custom_point_count - 1].y)
//             {

//                 if (custom_point_count < MAX_CUSTOM_POINTS)
//                 {
//                     custom_points[custom_point_count++] = (Point){x, y};
//                 }
//             }
//         }
//     }
// }

// void init_heart_shape(float r)
// {
//     custom_point_count = 0;
//     for (float t = 0; t <= 2 * PI; t += 0.1f)
//     {

//         float x = r * 16 * pow(sin(t), 3);
//         float y = -r * (13 * cos(t) - 5 * cos(2 * t) - 2 * cos(3 * t) - cos(4 * t));

//         custom_points[custom_point_count].x = x / 20.0f;
//         custom_points[custom_point_count].y = y / 20.0f;
//         custom_point_count++;
//         if (custom_point_count >= MAX_CUSTOM_POINTS)
//             break;
//     }
// }

// void init_wave_shape(float amplitude, float length, int cycles)
// {
//     custom_point_count = 0;
//     float step = 1.0f;
//     for (float x = 0; x <= length; x += step)
//     {
//         float y = amplitude * sin((2 * PI * cycles * x) / length);

//         custom_points[custom_point_count].x = x;
//         custom_points[custom_point_count].y = y;
//         custom_point_count++;
//         if (custom_point_count >= MAX_CUSTOM_POINTS)
//             break;
//     }
// }

// void init_custom_polygon_1()
// {

//     int predefined_count = predefined_point_count;

//     custom_point_count = predefined_count;

//     for (int i = 0; i < predefined_count; i++)
//     {
//         custom_points[i] = predefined_points[i];
//     }
// }

// int custom_shape_index = 0;
// int custom_initialized = 0;
// float custom_last_x = 0, custom_last_y = 0;

// void draw_custom_shape()
// {
//     if (move_flag == 1)
//     {
//         if (step_move == 0 && !custom_initialized)
//         {
//             // 初始化状态
//             custom_initialized = 1;
//             step_move = 1;
//             custom_shape_index = 0;
//             custom_last_x = 0;
//             custom_last_y = 0;

//             init_custom_polygon_1();
//         }

//         else if (step_move == 1)
//         {
//             if (custom_shape_index < custom_point_count)
//             {
//                 float dx = custom_points[custom_shape_index].x - custom_last_x;
//                 float dy = custom_points[custom_shape_index].y - custom_last_y;

//                 point_to_point((int)round(dx), (int)round(dy));

//                 custom_last_x = custom_points[custom_shape_index].x;
//                 custom_last_y = custom_points[custom_shape_index].y;

//                 custom_shape_index++;
//             }
//             else
//             {
//                 step_move = 2;
//             }
//         }

//         else if (step_move == 2)
//         {
//             move_flag = 0;
//             step_move = 0;
//             custom_initialized = 0;
//             custom_shape_index = 0;
//             choice_topic = 1;
//         }
//     }
// }



// void tracking_loop_old()
// {
//     if (!tracking_active)
//         return;

//     // int error_x = target_center_x - laser_x;
//     // int error_y = target_center_y - laser_y;
//     // if(error_x > 0)
//     // {

//     // }
//     x_pid.aim = (float)target_center_x;
//     x_pid.current = (float)laser_x;
//     PID_position(&x_pid);
//     y_pid.aim = (float)target_center_y;
//     y_pid.current = (float)laser_y;
//     PID_position(&y_pid);

//     move_x = (int)x_pid.output;
//     move_y = (int)y_pid.output;

//     if (fabs(move_x) > deadzone || fabs(move_y) > deadzone)
//     {
//         // 每步最大值限幅

//         if (move_x > x_pid.out_limit)
//             move_x = x_pid.out_limit;
//         else if (move_x < -x_pid.out_limit)
//             move_x = -x_pid.out_limit;

//         if (move_y > y_pid.out_limit)
//             move_y = y_pid.out_limit;
//         else if (move_y < -y_pid.out_limit)
//             move_y = -y_pid.out_limit;

//         // 确保至少移动1个步长（如果误差足够大）
//         if (fabs(x_pid.error) > deadzone && move_x == 0)
//         {
//             move_x = (x_pid.error > 0) ? 1 : -1;
//         }
//         if (fabs(y_pid.error) > deadzone && move_y == 0)
//         {
//             move_y = (y_pid.error > 0) ? 1 : -1;
//         }

//         point_to_point(move_x, move_y);
//         // stop_tracking();

//         // laser_x += move_x;
//         // laser_y += move_y;
//     }

//     if (x_pid.error > 50)
//     {
//         x_pid.p = 5;    // 响应快，推动大
//         x_pid.i = 0.00; // 减小积分，防止太多累积
//         x_pid.d = 0;
//         x_pid.out_limit = 100;

//         // y_pid.p = 3;
//         // y_pid.i = 0.00; // 减小积分，防止太多累积
//         // y_pid.d = 0;
//         // y_pid.out_limit = 100;
//     }

//     else if (x_pid.error < 50)
//     {
//         x_pid.p = 2;
//         x_pid.i = 0.013;
//         x_pid.d = 0;
//         x_pid.out_limit = 60;

//         // y_pid.p = 1;
//         // y_pid.i = 0.003;
//         // y_pid.d = 0;
//         // y_pid.out_limit = 60;
//     }
//     else if (x_pid.error < 10)
//     {
//         x_pid.p = 1;
//         x_pid.i = 0.003;
//         x_pid.d = 0;
//         x_pid.out_limit = 60;

//         // y_pid.p = 1;
//         // y_pid.i = 0.003;
//         // y_pid.d = 0;
//         // y_pid.out_limit = 60;
//     }

//     // total_error = sqrt(x_pid.error * x_pid.error + y_pid.error * y_pid.error);

//     // // 定时器参数
//     // if(total_error<300){
//     //     if (total_error >= 100)
//     //     {
//     //         x_pid.p = 5;    // 响应快，推动大
//     //         x_pid.i = 0.00; // 减小积分，防止太多累积
//     //         x_pid.d = 0;
//     //         x_pid.out_limit = 100;

//     //         y_pid.p = 3;
//     //         y_pid.i = 0.00; // 减小积分，防止太多累积
//     //         y_pid.d = 0;
//     //         y_pid.out_limit = 100;
//     //     }
//     //     else if (total_error >= 50)
//     //     {
//     //         x_pid.p = 3;    // 响应快，推动大
//     //         x_pid.i = 0.005; // 减小积分，防止太多累积
//     //         x_pid.d = 0;
//     //         x_pid.out_limit = 60;

//     //         y_pid.p = 2;    // 响应快，推动大
//     //         y_pid.i = 0.001; // 减小积分，防止太多累积
//     //         y_pid.d = 0;
//     //         y_pid.out_limit = 60;
//     //     }

//     //     else if (total_error > 5)
//     //     {

//     //         x_pid.p = 2;
//     //         x_pid.i = 0.013;
//     //         x_pid.d = 0;
//     //         x_pid.out_limit = 60;

//     //         y_pid.p = 1;
//     //         y_pid.i = 0.003;
//     //         y_pid.d = 0;
//     //         y_pid.out_limit = 60;
//     //     }
//     //     else
//     //     {
//     //         x_pid.p = 1;
//     //         x_pid.i = 0.003;
//     //         x_pid.d = 0;
//     //         x_pid.out_limit = 60;

//     //         y_pid.p = 1;
//     //         y_pid.i = 0.003;
//     //         y_pid.d = 0;
//     //         y_pid.out_limit = 60;
//     //     }

//     // else {

//     //     integral_x = 0;
//     //     integral_y = 0;
//     // }
// }

// |目标| ------------- |当前| 可能提升频率 会增多当前开环走的次数，从而更接近目标，
// 但是这时没有闭环控制，也就意味着可能会超过目标值，造成负效应
// 手段:1调pid，2修改频率，但是pid的参数会影响每一次走的值，这两个方式相互耦合
// 定时器能不能算过来高频率的冗长代码

// 卡尔曼/低通滤波   误差值采集过慢，可能权重无意义

// int step_index = 0;
// float step_dx = 0, step_dy = 0;
// int remaining_steps = 0;

// float kp_dynamic, ki_dynamic;

// void tracking_loop_1() {
//     if (!tracking_active) return;

//     // 插值进行中
//     if (remaining_steps > 0) {
//         int move_step_x = (int)(step_dx);
//         int move_step_y = (int)(step_dy);

//         if (move_step_x != 0 || move_step_y != 0) {
//             point_to_point(move_step_x, move_step_y);
//             laser_x += move_step_x;
//             laser_y += move_step_y;
//         }

//         step_index++;
//         remaining_steps--;
//         return;
//     }

//     // 当前误差
//     int error_x = target_center_x - laser_x;
//     int error_y = target_center_y - laser_y;
//     float total_error = sqrt(error_x * error_x + error_y * error_y);

//     // === 动态调节 PID 参数 ===
//     if (total_error > 150) {
//         kp_dynamic = 5.0;
//         ki_dynamic = 0.001; // 快速靠近时避免积分累积太多
//     } else if (total_error > 80) {
//         kp_dynamic = 3.0;
//         ki_dynamic = 0.003;
//     } else {
//         kp_dynamic = 1.5;  // 误差小了，P减小，避免震荡
//         ki_dynamic = 0.01; // I增大，增加稳定性
//     }

//     // PID 控制计算
//     float p_x = error_x * kp_dynamic;
//     float p_y = error_y * kp_dynamic;

//     integral_x += error_x * ki_dynamic;
//     integral_y += error_y * ki_dynamic;

//     float d_x = (error_x - last_error_x) * kd;
//     float d_y = (error_y - last_error_y) * kd;

//     move_x = (int)(p_x + integral_x + d_x);
//     move_y = (int)(p_y + integral_y + d_y);

//     // 误差足够大直接快速移动，不插步
//     if (total_error > 80) {
//         move_x = (move_x > max_step) ? max_step : (move_x < -max_step) ? -max_step : move_x;
//         move_y = (move_y > max_step) ? max_step : (move_y < -max_step) ? -max_step : move_y;

//         if (fabs(error_x) > deadzone && move_x == 0) move_x = (error_x > 0) ? 1 : -1;
//         if (fabs(error_y) > deadzone && move_y == 0) move_y = (error_y > 0) ? 1 : -1;

//         point_to_point(move_x, move_y);
//         laser_x += move_x;
//         laser_y += move_y;

//         last_error_x = error_x;
//         last_error_y = error_y;
//     }
//     // 误差较小时，插值平滑控制
//     else if (total_error > 5) {
//         step_dx = (float)move_x / INTERPOLATION_STEPS;
//         step_dy = (float)move_y / INTERPOLATION_STEPS;
//         step_index = 0;
//         remaining_steps = INTERPOLATION_STEPS;

//         last_error_x = error_x;
//         last_error_y = error_y;
//     } else {
//         integral_x = 0;
//         integral_y = 0;
//     }
// }

//// int target_x=0;int target_y=0;//目标值

// int current_laser_x=0;int current_laser_y=0;
// int current_motor_x=0;int current_motor_y=0;

// void tarce_point(int target_x,int target_y) {

//    if(move_flag == 1) {

//        x = target_x-current_laser_x;
//        y = target_y-current_laser_y;
//        if(abs(y)<4&&abs(x)<4){step_move=2;}
//        else if(4<abs(y)<8&&4<abs(x)<8){step_move=1;}

//        // 初始化
//        if(step_move == 0 && !initialized) {

//            // Emm_V5_Origin_Set_O(&huart3);
//            // Emm_V5_Origin_Set_O(&huart6);

//            current_angle = 0;
//            segment = 1;
//            initialized = 1;
//            step_move = 1;

//            flag_uart3_x =flag_uart6_y=1;
//        }
//
//        //第一阶段 双轴一块动
//        else if(step_move == 1) {

//            if(flag_uart3_x&&flag_uart6_y) { // 等待上一段完成

//                flag_uart3_x = 0;

//                int dir_x = x > 0 ? 1 : 0;

//
//                current_motor_x++;
//                Emm_V50_Pos_Control(&huart3, dir_x, 20, (int)fabs(current_motor_x));
//                HAL_Delay(2);
//
//                flag_uart6_y = 0;
//                int dir_y = y > 0 ? 0 : 1;
//                current_motor_y++;
//
//                Emm_V50_Pos_Control(&huart3, dir_y, 20, (int)fabs(current_motor_y));
//                HAL_Delay(2);
//

//            }

//        }

//        //第二阶段 x y 分开移动，防止出现一个轴到 另一个没到
//        else if(step_move == 2) {

//            //如果abs x,y 都比较小 就判定完成了
//            if(abs(x)<3){flag_uart3_x = 0;}
//            if(abs(y)<3){flag_uart6_y = 0;}

//            if(flag_uart3_x == 0&&flag_uart6_y ==0){step_move==3;}

//            if(flag_uart3_x) { // 等待上一段完成

//                flag_uart3_x = 0;
//                int dir_x = x > 0 ? 1 : 0;
//
//                current_motor_x++;
//                Emm_V50_Pos_Control(&huart3, dir_x, 20, (int)fabs(current_motor_x));
//                HAL_Delay(2);
//            }

//            if(flag_uart6_y) { // 等待上一段完成

//                flag_uart6_y = 0;
//
//                int dir_y = y > 0 ? 0 : 1;

//                current_motor_y++;
//
//                Emm_V50_Pos_Control(&huart3, dir_y, 20, (int)fabs(current_motor_y));
//                HAL_Delay(2);
//

//            }
//

//        }
//        else if(step_move == 3) {

//            // if(flag_uart3_x && flag_uart6_y) {

////                Emm_V5_Origin_Trigger_Return(&huart3);
////                Emm_V5_Origin_Trigger_Return(&huart6);

//                current_laser_x = target_x;  // 更新当前位置
//                current_laser_y = target_y;

//                move_flag = 1;
//                step_move = 0;
//                initialized = 0;

//                choice_topic=77;
//				segment=1;
//
//            // }
//        }
//
//    }
//}

// void my_trace_point(int target_x, int target_y)
//{
//     // 避免除以零和无效移动（目标点与当前点重合）
//     if (target_x == 0 && target_y == 0)
//         return;

//    float speed_ratio = 0.0f;  // 速度比例（y方向速度 / x方向速度）
//    int vx = 10;               // x方向基础速度
//    int vy = 10;               // y方向速度（将根据比例调整）

//    // 计算方向（1为正方向，0为负方向，根据实际电机定义调整）
//    int dir_x = (target_x > 0) ? 1 : 0;
//    int dir_y = (target_y > 0) ? 0 : 1;  // 注意这里的方向定义是否与电机匹配

//    // 处理斜率存在的情况（x方向有移动）
//    if (target_x != 0)
//    {
//        // 计算速度比例（使用浮点确保精度）
//        speed_ratio = (float)target_y / target_x;
//
//        // 根据比例调整y方向速度，确保运动时间相同
//        // 取绝对值是因为方向已由dir_y控制，速度只表示快慢
//        vy = (int)(fabs(speed_ratio) * vx);
//
//        // 避免速度为0导致的卡死（当y方向移动量极小时）
//        if (vy == 0 && target_y != 0)
//            vy = 1;
//    }
//    // 处理斜率不存在的情况（垂直移动，x方向无移动）
//    else
//    {
//        // x方向不移动（脉冲数为0）
//        target_x = 0;
//        // y方向使用基础速度
//        vy = 10;
//    }

//    // 发送x方向运动指令（脉冲数为绝对值，方向由dir_x控制）
//    Emm_V50_Pos_Control(&huart3, dir_x, vx, abs(target_x));
//    HAL_Delay(2);
//    // 发送y方向运动指令（脉冲数为绝对值，方向由dir_y控制）
//    Emm_V50_Pos_Control(&huart6, dir_y, vy, abs(target_y));
//    HAL_Delay(2);
//}

// void draw_line(int x1, int y1, int x2, int y2) {
//
//     int dx = abs(x2 - x1);
//     int dy = abs(y2 - y1);
//     int steps = 5;  //细分步数
//
//
//     float x_inc = (float)(x2 - x1) / steps;     // 计算步进增量
//     float y_inc = (float)(y2 - y1) / steps;
//
//     float current_x = x1;
//     float current_y = y1;
//
//
//     for(int i = 0; i <= steps; i++) {
//         trace_point((int)current_x, (int)current_y);  // 分段追踪
//         current_x += x_inc;
//         current_y += y_inc;
//
//         // 等待当前点完成
//         while(move_flag == 1) {

//            // 可以在这里添加超时检测或其他逻辑

//        }

//    }
//}

// void draw_rectangle(int x, int y, int width, int height) {
//     int x1 = x;
//     int y1 = y;
//     int x2 = x + width;
//     int y2 = y + height;
//
//     draw_line(x1, y1, x2, y1);  // 上边
//     draw_line(x2, y1, x2, y2);  // 右边
//     draw_line(x2, y2, x1, y2);  // 下边
//     draw_line(x1, y2, x1, y1);  // 左边
// }

// void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
//     draw_line(x1, y1, x2, y2);
//     draw_line(x2, y2, x3, y3);
//     draw_line(x3, y3, x1, y1);
// }

// void my_trace_point(int target_x, int target_y)
// {
//     // 目标点为当前点（原点），直接返回
//     if(target_x == 0 && target_y == 0)
//         return;

//     // 计算x、y方向总脉冲数（绝对值，绝对位置模式下的目标位置）
//     int32_t target_abs_x = fabs(target_x);
//     int32_t target_abs_y = fabs(target_y);

//     // 方向（1为正方向，0为负方向，根据实际电机定义调整）
//     int dir_x = (target_x > 0) ? 1 : 0;
//     int dir_y = (target_y > 0) ? 0 : 1;

//     // 固定速度（两个电机速度相同）
//     const int speed = 10;

//     // 累计误差（用于动态调整每一步的移动量）
//     int32_t error = 0;
//     // 当前绝对位置
//     int32_t current_abs_x = 0, current_abs_y = 0;

//     // 确定主要移动方向（步数多的方向）
//     if(target_abs_x >= target_abs_y)
//     {
//         // x方向为主要方向，每步至少移动x轴1个脉冲
//         while(current_abs_x < target_abs_x || current_abs_y < target_abs_y)
//         {
//             // 每次至少移动x轴1个脉冲
//             int step_x = 1;
//             current_abs_x += step_x;
//             if(current_abs_x > target_abs_x)
//                 current_abs_x = target_abs_x;  // 避免超调

//             // 累计误差 = 2*dy - dx（Bresenham算法核心）
//             error += 2 * target_abs_y;
//             // 当误差超过dx时，移动y轴1个脉冲，并修正误差
//             int step_y = 0;
//             if(error > target_abs_x)
//             {
//                 step_y = 1;
//                 current_abs_y += step_y;
//                 if(current_abs_y > target_abs_y)
//                     current_abs_y = target_abs_y;  // 避免超调
//                 error -= 2 * target_abs_x;
//             }

//             // 发送x轴移动指令（绝对位置模式）
//             if(step_x > 0)
//             {
//                 // 发送到当前绝对位置
//                 Emm_V50_Pos_Control(&huart3, dir_x, speed, current_abs_x);
//                 HAL_Delay(1);

//             }

//             // 发送y轴移动指令（绝对位置模式）
//             if(step_y > 0)
//             {
//                 // 发送到当前绝对位置
//                 Emm_V50_Pos_Control(&huart6, dir_y, speed, current_abs_y);
//                 HAL_Delay(1);

//             }
//         }
//     }
//     else
//     {
//         // y方向为主要方向，每步至少移动y轴1个脉冲
//         while(current_abs_x < target_abs_x || current_abs_y < target_abs_y)
//         {
//             // 每次至少移动y轴1个脉冲
//             int step_y = 1;
//             current_abs_y += step_y;
//             if(current_abs_y > target_abs_y)
//                 current_abs_y = target_abs_y;

//             // 累计误差 = 2*dx - dy
//             error += 2 * target_abs_x;
//             // 当误差超过dy时，移动x轴1个脉冲，并修正误差
//             int step_x = 0;
//             if(error > target_abs_y)
//             {
//                 step_x = 1;
//                 current_abs_x += step_x;
//                 if(current_abs_x > target_abs_x)
//                     current_abs_x = target_abs_x;
//                 error -= 2 * target_abs_y;
//             }

//             // 发送y轴移动指令（绝对位置模式）
//             if(step_y > 0)
//             {
//                 Emm_V50_Pos_Control(&huart6, dir_y, speed, current_abs_y);
//                 HAL_Delay(1);
//             }

//             // 发送x轴移动指令（绝对位置模式）
//             if(step_x > 0)
//             {
//                 Emm_V50_Pos_Control(&huart3, dir_x, speed, current_abs_x);
//                 HAL_Delay(1);
//             }
//         }
//     }
// }
