#include "my_common_headers.h"

#define motor_time_x 3500
#define motor_time_y 3000

#define maichong_x 60
#define maichong_y 60

#define center_x 6000
#define center_y 7000


#define chess_time_total 500
#define rotary_angle 3.9

#define PI 3.14
// #define cos 99
// #define sin 6


int move_flag=1;

//是每一个动作执行
void Topic_1(){

    if(move_flag==1){
        
        if(step_move==0){ 
        	
            step_total_x=1;

            if (step_total_x==1){step_move=1;}
        }
        
        
        

        else if (step_move==1){
        
            x_move(3000,2);
            
            
            if (step_total_x==2) {step_move=2;}     
        }

        
    

        
        else if (step_move==2){
        	

            x_move(3000,1);

            if (step_total_x==3) {step_move=3;}      
            }

    
        else if (step_move==3){
            
            if(step_total_x==3){

            
                HAL_GPIO_WritePin(EN_X1_GPIO_Port, EN_X1_Pin, GPIO_PIN_RESET); //关电机

                HAL_GPIO_WritePin(EN_Y_GPIO_Port, EN_Y_Pin, GPIO_PIN_RESET); 

                // chess_reset();

                move_flag=0;

                }

        }    
        }
	

}




void draw_circular(float r) {
    static float angle = 0.0;  // 静态变量，保持角度状态
    static int quadrant = 0;   // 当前象限（0~3）
    int x_dir = 1, y_dir = 1;  // 方向控制（可根据象限调整）

    if (move_flag == 1) {
        if (step_move == 0) { 
            // 初始化，移动到圆的起点 (r, 0)
            x_move(r, x_dir);
            if (step_total_x == 1) { 
                step_move = 1;
                angle = 0.0;  // 重置角度
                quadrant = 0; // 从第一象限开始
            }
        }
        else if (step_move == 1) {
            // 画四分之一圆（角度 0° → 90°）
            float angle_step = 0.01f;  // 角度增量（越小越平滑，但速度越慢）
            angle += angle_step;

            if (angle <= PI / 2) {  // 第一象限（0~π/2）
                x_move(r * cos(angle) - r * cos(angle - angle_step), x_dir);
                y_move(r * sin(angle) - r * sin(angle - angle_step), y_dir);
            }
            else {
                angle = 0.0;  // 重置角度
                quadrant++;    // 进入下一象限
                if (quadrant >= 4) {  // 已完成整圆
                    step_move = 2;    // 进入结束状态
                }
            }
        }
        else if (step_move == 2) {
            // 结束动作，关闭电机
            HAL_GPIO_WritePin(EN_X1_GPIO_Port, EN_X1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(EN_Y_GPIO_Port, EN_Y_Pin, GPIO_PIN_RESET);
            move_flag = 0;  // 运动结束
        }
    }
}




// 定义最大路径点数
#define MAX_POINTS 10

// 存储目标点（摄像头返回的坐标）
typedef struct {
    float x;
    float y;
} Point;

Point path[MAX_POINTS];  // 路径点数组
int current_point = 0;   // 当前目标点索引
int total_points = 0;    // 总路径点数

// 初始化路径（摄像头返回的坐标）
void init_path(Point* points, int count) {
    for (int i = 0; i < count; i++) {
        path[i] = points[i];
    }
    total_points = count;
    current_point = 0;
}

// 任意图形轨迹运动
void draw_path() {
    static int x_dir = 1, y_dir = 1;  // 方向控制
    static float x_target = 0, y_target = 0;  // 当前目标位置
    static float x_current = 0, y_current = 0;  // 当前位置

    if (move_flag == 1) {
        if (step_move == 0) {
            // 初始化：移动到第一个点
            x_target = path[current_point].x;
            y_target = path[current_point].y;
            step_move = 1;
        }
        else if (step_move == 1) {
            // 计算当前点到目标点的位移
            float dx = x_target - x_current;
            float dy = y_target - y_current;

            // 计算方向
            x_dir = (dx >= 0) ? 1 : 2;  // 1=正方向, 2=反方向
            y_dir = (dy >= 0) ? 1 : 2;

            // 计算步数（假设1步=1单位距离，可调整）
            int steps_x = (int)fabs(dx);
            int steps_y = (int)fabs(dy);

            // 执行运动
            x_move(steps_x, x_dir);
            y_move(steps_y, y_dir);

            // 更新当前位置
            x_current += (x_dir == 1) ? steps_x : -steps_x;
            y_current += (y_dir == 1) ? steps_y : -steps_y;

            // 检查是否到达目标点
            if (step_total_x >= steps_x && step_total_y >= steps_y) {
                current_point++;  // 移动到下一个点
                if (current_point >= total_points) {
                    step_move = 2;  // 所有点走完，结束
                } else {
                    x_target = path[current_point].x;
                    y_target = path[current_point].y;
                }
            }
        }
        else if (step_move == 2) {
            // 运动结束，关闭电机
            HAL_GPIO_WritePin(EN_X1_GPIO_Port, EN_X1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(EN_Y_GPIO_Port, EN_Y_Pin, GPIO_PIN_RESET);
            move_flag = 0;
        }
    }
}




