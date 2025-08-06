#include "my_common_headers.h"




#define PI 3.14
// #define cos 99
// #define sin 6

#define default_speed_x 5
#define default_speed_y 5




int aim_speed_a, aim_speed_b;

volatile float speed_a = 0;
volatile float speed_b = 0;




uint8_t uart3_receive[4];
// 1 push  2 right 3 left 4 down 5 up
void main_menu(void)
{
    if(key[3].single_flag)
    {
        aim_speed_a += 50;

        


        choice_topic=1; 
//			Emm_V50_Pos_Control(&huart6, 1, 10, 1000); 

        key[3].single_flag = 0;
    }

    if(key[4].single_flag)
    {
        aim_speed_a -= 50;


        choice_topic=0; 
//			Emm_V50_Pos_Control(&huart6, 0, 10, 1000); 

        key[4].single_flag = 0;
    }

    if(key[1].single_flag)
    {
        aim_speed_a += 50;

        
        Emm_V50_Pos_Control(&huart3, 0, default_speed_x , 3000);
        HAL_Delay(10);
        Emm_V50_Pos_Control(&huart6, 0, default_speed_y , 3000);

       

        key[1].single_flag = 0;
    }

    if(key[2].single_flag)
    {
        aim_speed_a -= 50;
        Emm_V50_Pos_Control(&huart3, 1, default_speed_x , 5000);
        HAL_Delay(10);
        Emm_V50_Pos_Control(&huart6, 1, default_speed_y , 5000);

     

        key[2].single_flag = 0;
    }


}




int move_flag=1;



int flag_uart6_y, flag_uart3_x = 0;

int step_move=0;

float x = 0.0;
float y =  0.0;

int initialized = 0;
float angle_step = PI/2/100; // 将1/4圆分为10小段
float current_angle = 0;
int segment = 0; // 当前1/4圆段(0-3)

//x1 是往右 y0 是往下

void draw_circular(float r) {

    if(move_flag == 1) {
        // 初始化
        if(step_move == 0 && !initialized) {

            // Emm_V5_Origin_Set_O(&huart3);
            // Emm_V5_Origin_Set_O(&huart6);

            current_angle = 0;
            segment = 1;
            initialized = 1;
            step_move = 1;

                x = r * cos(current_angle);
                int dir_x = x > 0 ? 1 : 0;
                Emm_V50_Pos_Control(&huart3, dir_x, 20, (int)fabs(x));
                HAL_Delay(1000);

            flag_uart3_x =flag_uart6_y=1;
        }
        
      
        else if(step_move == 1) {



            if(flag_uart3_x && flag_uart6_y) { // 等待上一段完成

                flag_uart3_x = 0;
                flag_uart6_y = 0;
                

                    x = r * cos(current_angle);
                    int dir_x = x > 0 ? 1 : 0;
                    Emm_V50_Pos_Control(&huart3, dir_x, 10, (int)fabs(x));

                    HAL_Delay(2);
                    y = r * sin(current_angle);
                    int dir_y = y > 0 ? 0 : 1;
                    Emm_V50_Pos_Control(&huart6,dir_y , 10, (int)fabs(y)); 
                    HAL_Delay(2);
                

                current_angle += angle_step;
                
                // 当前1/4圆完成
                if(segment==1){if(current_angle >= PI/2) {segment++;}}
                else if(segment==2){if(current_angle >= PI*1.0) {segment++;}}
                else if(segment==3){if(current_angle >= PI*3/2) {segment++;}}
                else if(segment==4){if(current_angle >= PI*2.0) {step_move=2;}}

            }

        }
       
        else if(step_move == 2) {

            if(flag_uart3_x && flag_uart6_y) {

//                Emm_V5_Origin_Trigger_Return(&huart3);
//                Emm_V5_Origin_Trigger_Return(&huart6);

                move_flag = 1;
                step_move = 0;
                initialized = 0;

                choice_topic=77;
				segment=1;
                
            }

           
        }
         

    }
}






// int target_x=0;int target_y=0;//目标值

int current_laser_x=0;int current_laser_y=0;
int current_motor_x=0;int current_motor_y=0;

void tarce_point(int target_x,int target_y) {

    if(move_flag == 1) {


        x = target_x-current_laser_x;
        y = target_y-current_laser_y;  
        if(abs(y)<4&&abs(x)<4){step_move=2;}
        else if(4<abs(y)<8&&4<abs(x)<8){step_move=1;}

        // 初始化
        if(step_move == 0 && !initialized) {

            // Emm_V5_Origin_Set_O(&huart3);
            // Emm_V5_Origin_Set_O(&huart6);

            current_angle = 0;
            segment = 1;
            initialized = 1;
            step_move = 1;

            flag_uart3_x =flag_uart6_y=1;
        }
        
        //第一阶段 双轴一块动
        else if(step_move == 1) {

            if(flag_uart3_x&&flag_uart6_y) { // 等待上一段完成

                flag_uart3_x = 0;

                int dir_x = x > 0 ? 1 : 0;

                                
                current_motor_x++;           
                Emm_V50_Pos_Control(&huart3, dir_x, 20, (int)fabs(current_motor_x));
                HAL_Delay(2);
            
                flag_uart6_y = 0;
                int dir_y = y > 0 ? 0 : 1;
                current_motor_y++;
        
                Emm_V50_Pos_Control(&huart3, dir_y, 20, (int)fabs(current_motor_y));
                HAL_Delay(2);
        

            }

        }

        //第二阶段 x y 分开移动，防止出现一个轴到 另一个没到
        else if(step_move == 2) {

            //如果abs x,y 都比较小 就判定完成了
            if(abs(x)<3){flag_uart3_x = 0;}
            if(abs(y)<3){flag_uart6_y = 0;}

            if(flag_uart3_x == 0&&flag_uart6_y ==0){step_move==3;}

            if(flag_uart3_x) { // 等待上一段完成

                flag_uart3_x = 0;
                int dir_x = x > 0 ? 1 : 0;
                                        
                current_motor_x++;           
                Emm_V50_Pos_Control(&huart3, dir_x, 20, (int)fabs(current_motor_x));
                HAL_Delay(2);
            }

            if(flag_uart6_y) { // 等待上一段完成

                flag_uart6_y = 0;
                
                int dir_y = y > 0 ? 0 : 1;

                current_motor_y++;
        
                Emm_V50_Pos_Control(&huart3, dir_y, 20, (int)fabs(current_motor_y));
                HAL_Delay(2);
        

            }
            

        }       
        else if(step_move == 3) {

            // if(flag_uart3_x && flag_uart6_y) {

//                Emm_V5_Origin_Trigger_Return(&huart3);
//                Emm_V5_Origin_Trigger_Return(&huart6);

                current_laser_x = target_x;  // 更新当前位置
                current_laser_y = target_y;

                move_flag = 1;
                step_move = 0;
                initialized = 0;

                choice_topic=77;
				segment=1;
                
            // }
        }
         
    }
}




void draw_line(int x1, int y1, int x2, int y2) {
    
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int steps = 5;  //细分步数
    
    
    float x_inc = (float)(x2 - x1) / steps;     // 计算步进增量
    float y_inc = (float)(y2 - y1) / steps;
    
    float current_x = x1;
    float current_y = y1;
    
    
    for(int i = 0; i <= steps; i++) {
        trace_point((int)current_x, (int)current_y);  // 分段追踪
        current_x += x_inc;
        current_y += y_inc;
        
        // 等待当前点完成
        while(move_flag == 1) {


            // 可以在这里添加超时检测或其他逻辑

        }


    }
}


void draw_rectangle(int x, int y, int width, int height) {
    int x1 = x;
    int y1 = y;
    int x2 = x + width;
    int y2 = y + height;
    
    draw_line(x1, y1, x2, y1);  // 上边
    draw_line(x2, y1, x2, y2);  // 右边
    draw_line(x2, y2, x1, y2);  // 下边
    draw_line(x1, y2, x1, y1);  // 左边
}



void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(x1, y1, x2, y2);
    draw_line(x2, y2, x3, y3);
    draw_line(x3, y3, x1, y1);
}