#include "my_common_headers.h"
#include "ti_msp_dl_config.h"

#include "stdbool.h"

SystemState current_state = STATE_NORMAL_TRACING;  // 初始化为正常巡线
uint8_t left_turn_complete = 0;
uint16_t turn_counter = 0;


int GREY_PINS[] = {
    GPIO_Grey_PIN_10_PIN,
    GPIO_Grey_PIN_11_PIN,
    GPIO_Grey_PIN_12_PIN,
    GPIO_Grey_PIN_13_PIN,
    GPIO_Grey_PIN_14_PIN,
    GPIO_Grey_PIN_15_PIN,
    GPIO_Grey_PIN_16_PIN,
    GPIO_Grey_PIN_17_PIN
};

//grey_state_1 = 1检测到黑线，=0未检测到  ,,,,,, 悬空=全测到
uint32_t grey_state[8] = {0};
int grey_state_1[8] = {0};


/**
 * @brief 示例：打印灰度传感器状态
 * @return 无
 */
void print_grayscale_state(void)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        printf("grey_state_1:%d,%u\r\n",i,grey_state_1[i]);
//     display_6_8_number(i*8,3,grey_state[i]);    
    }
    printf("\r\n\r\n");

}


uint8_t left_count = 0, right_count = 0, turning_sta = 0;

/**
 * @brief 读取八路灰度传感器状态
 * @return 无                                grey_state[]
 */

int R4=0;
int R3=0;
int R2=0;
int R1=0;
int L1=0;
int L2=0;
int L3=0;
int L4=0;
int xunji_pwm=0;
                           


void read_grayscale_sensors(void)
{
//    // 转向过程中不更新计数（避免干扰）
//    if (current_state == STATE_TURNING_LEFT) 
//        return;
    
    // 循环读取8路灰度传感器
    for (uint8_t i = 0; i < 8; i++) 
        grey_state[i] = DL_GPIO_readPins(GPIOB, GREY_PINS[i]);
    
    // 转换为0/1状态
    for (uint8_t i = 0; i < 8; i++) 
        grey_state_1[i] = grey_state[i] ? 0 : 1;  // 简化判断

    // 更新 L4-L1, R1-R4 的状态（1=高电平，0=低电平）
    R4 = grey_state_1[0];  
    R3 = grey_state_1[1];  
    R2 = grey_state_1[2];  
    R1 = grey_state_1[3];  
    L1 = grey_state_1[4];  
    L2 = grey_state_1[5];  
    L3 = grey_state_1[6];  
    L4 = grey_state_1[7];  


    // 统计4-7路传感器高电平数量（触发转向的条件）
    left_count = 0;  // 每次读取前清零，避免累计
    for (uint8_t i = 4; i < 8; i++) 
    {
        if (grey_state_1[i] == 1) 
            left_count++;
    }
    if(grey_state_1[1] && grey_state_1[2] && grey_state_1[3] && grey_state_1[4] && grey_state_1[5] && grey_state_1[6] && grey_state_1[7])
        left_count = 0;
		
}  
float low_pass_fliter(int input)
{
    static float last=0;
    last = 0.02 * last + 0.98* (float)input;
    return last;
}

float out;
void trace_line_grey(int speed_a, int speed_b)
{
    // 1. 灰度传感器偏差计算（保持不变）
    int now = 0;
//    if(grey_state_1[0]) now = 12;         //r
    
     if(grey_state_1[1]) now += 3;
    else if(grey_state_1[2]) now += 2;
    else if(grey_state_1[3]) now +=1;

//    if(grey_state_1[7]) now = -16;
    
    if(grey_state_1[6]) now += -3;
    else if(grey_state_1[5]) now += -2;
    else if(grey_state_1[4]) now += -1;  
    
//    if (grey_state_1[1] && grey_state_1[2] && grey_state_1[3] && 
//        grey_state_1[4] && grey_state_1[5] && grey_state_1[6]) {
//        now = 0;     }
            
    // 2. 低通滤波（保持不变）
    float f_now = low_pass_fliter(now);     
    
    // 3. PID参数（初始值建议调整）
    float p = 100;    // 比例系数（从小组大试）
    float i = 0;    // 积分系数（先设0，调完P再加）
    float d = 0;    // 微分系数（最后加）
    
    // 4. 误差计算
    float tar = 0;               // 目标偏差（中线）
    float err = tar - f_now;     // 当前误差
    
    // 5. 积分项（增加限幅，避免饱和）
    static float err_all = 0;
//    const float I_MAX = 50.0f;   // 积分上限（根据电机最大输出调整）
//    const float I_MIN = -50.0f;
//    err_all += err;
//    if(err_all > I_MAX) err_all = I_MAX;  // 积分限幅
//    if(err_all < I_MIN) err_all = I_MIN;
    
    // 6. 微分项（修正符号）
    static float last_err = 0;   // 上一次误差（初始化为0）
    float diff = err - last_err; // 当前误差 - 上一次误差（正确的变化率）
    last_err = err;              // 更新上一次误差
    
    // 7. PID输出计算
    out = p * err + + d * diff;
    
    // 8. 电机输出限幅（避免超过电机能力）
//    const int MOTOR_MAX = 300;   // 电机最大速度（根据实际设定）
//    const int MOTOR_MIN = -300;
//    if(out > MOTOR_MAX) out = MOTOR_MAX;
//    if(out < MOTOR_MIN) out = MOTOR_MIN;
    
    // 9. 控制电机（左电机加偏差，右电机减偏差，符合巡线逻辑）
   motor_a(speed_a - (int)out);
   motor_b(speed_b + (int)out);
}







