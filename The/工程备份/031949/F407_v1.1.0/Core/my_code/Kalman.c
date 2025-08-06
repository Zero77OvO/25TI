
#include "my_common_headers.h"


#define DT 0.05  // 时间间隔，单位秒（20fps -> 每帧50ms）



float A[4][4] = {
    {1, 0, DT, 0},
    {0, 1, 0, DT},
    {0, 0, 1,  0},
    {0, 0, 0,  1}
};

float H[2][4] = {
    {1, 0, 0, 0},
    {0, 1, 0, 0}
};

float Q[4][4] = {   // 过程噪声协方差
    {1e-2, 0, 0, 0},
    {0, 1e-2, 0, 0},
    {0, 0, 1e-1, 0},
    {0, 0, 0, 1e-1}
};

float R[2][2] = {   // 测量噪声协方差
    {2, 0},
    {0, 2}
};

// 初始化卡尔曼滤波器
void kalman_init(KalmanFilter *kf, float x0, float y0) {
    memset(kf, 0, sizeof(KalmanFilter));
    kf->x[0] = x0;
    kf->x[1] = y0;

    // 初始协方差
    for (int i = 0; i < 4; ++i)
        kf->P[i][i] = 1;
}

// 矩阵乘法：C = A x B（4x4和4x4）
void mat_mult_4x4(float C[4][4], float A[4][4], float B[4][4]) {
    float temp[4][4] = {0};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            for (int k = 0; k < 4; ++k)
                temp[i][j] += A[i][k] * B[k][j];
    memcpy(C, temp, sizeof(temp));
}

// 预测步骤
void kalman_predict(KalmanFilter *kf) {
    float x_new[4];
    float AP[4][4], At[4][4];

    // x = A * x
    for (int i = 0; i < 4; ++i) {
        x_new[i] = 0;
        for (int j = 0; j < 4; ++j)
            x_new[i] += A[i][j] * kf->x[j];
    }
    memcpy(kf->x, x_new, sizeof(x_new));

    // P = A*P*A^T + Q
    mat_mult_4x4(AP, A, kf->P);

    // transpose A
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            At[i][j] = A[j][i];

    mat_mult_4x4(kf->P, AP, At);
    // Add process noise Q
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            kf->P[i][j] += Q[i][j];
}

// 更新步骤（输入图像测得的新x,y）
void kalman_update(KalmanFilter *kf, float meas_x, float meas_y) {
    float z[2] = {meas_x, meas_y};
    float y[2];  // 观测残差
    float S[2][2];
    float K[4][2];

    // y = z - H * x
    for (int i = 0; i < 2; ++i) {
        y[i] = z[i];
        for (int j = 0; j < 4; ++j)
            y[i] -= H[i][j] * kf->x[j];
    }

    // S = H * P * H^T + R
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j) {
            S[i][j] = R[i][j];
            for (int k = 0; k < 4; ++k)
                for (int l = 0; l < 4; ++l)
                    S[i][j] += H[i][k] * kf->P[k][l] * H[j][l];
        }

    // K = P * H^T * S^-1
    float S_inv[2][2];
    float det = S[0][0]*S[1][1] - S[0][1]*S[1][0];
    S_inv[0][0] =  S[1][1] / det;
    S_inv[0][1] = -S[0][1] / det;
    S_inv[1][0] = -S[1][0] / det;
    S_inv[1][1] =  S[0][0] / det;

    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 2; ++j) {
            K[i][j] = 0;
            for (int k = 0; k < 4; ++k)
                for (int l = 0; l < 2; ++l)
                    K[i][j] += kf->P[i][k] * H[l][k] * S_inv[l][j];
        }

    // x = x + K*y
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 2; ++j)
            kf->x[i] += K[i][j] * y[j];
}

// 获取预测值
void kalman_get_xy(KalmanFilter *kf, float *x, float *y) {
    *x = kf->x[0];
    *y = kf->x[1];
}
