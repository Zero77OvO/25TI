#ifndef __GREY_H
#define __GREY_H

void print_grayscale_state(void);
void read_grayscale_sensors(void);
void trace_line_grey(int speed_a, int speed_b);
void trace_line_dir(int speed_a, int speed_b);
extern uint8_t turning_sta;
extern uint8_t left_count;

extern int grey_state_1[];
extern uint32_t grey_state[];  

extern float out;
typedef enum {
    STATE_NORMAL_TRACING,
    STATE_TURNING_LEFT,
    STATE_MISSION_COMPLETE
} SystemState;

extern SystemState current_state;
extern uint8_t left_turn_complete;
extern uint16_t turn_counter;



#endif
