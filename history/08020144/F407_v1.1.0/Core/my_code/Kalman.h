#ifndef KALMAN_h
#define KALMAN_h

// 状态变量：x, y, vx, vy
typedef struct {
    float x[4];     // 状态向量
    float P[4][4];  // 协方差矩阵
} KalmanFilter;


void kalman_init(KalmanFilter *kf, float x0, float y0) ;

void mat_mult_4x4(float C[4][4], float A[4][4], float B[4][4]) ;

void kalman_predict(KalmanFilter *kf);
void kalman_update(KalmanFilter *kf, float meas_x, float meas_y) ;
void kalman_get_xy(KalmanFilter *kf, float *x, float *y) ;

#endif /* KALMAN_h */


