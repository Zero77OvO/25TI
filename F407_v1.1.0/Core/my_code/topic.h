#ifndef TOPIC_H
#define TOPIC_H



void topic_2(void);
void topic_3_1(void);
void topic_3_2(void);
void reset_num(void);
void topic_4(void);


extern int topic_count;
extern int delay_time;

extern int delay_control_time;

typedef struct { int x; int y; } Point;  // 你用的是整数坐标

extern const Point predefined_points[];
extern const int predefined_point_count;

#endif
