#include "my_common_headers.h"



//在这 可以写题的流程



//直接打靶
void topic_2(){

    tracking_loop();

}




int delay_time=0; // 运动间隔的时间



//左摆头
void topic_3_1(){

    //找到框了 有坐标
    if(flag_uart3_x==1){


        tracking_loop();

    }

    else{
        
        point_to_point(500,0);

        
    }


}

//右摆头
void topic_3_2(){

    //找到框了 有坐标
    if(flag_uart3_x==1){


        tracking_loop();

    }

    else{

        point_to_point(500,0);

        
    }


}

void reset_num(){



laser_x = 0, laser_y = 0;
tracking_active = 0;

move_x=0;
move_y=0;

total_error = 0;
flag_uart3_x=0;

choice_topic=98;
}



