#include "KalmanFilter.h" 

float Pid_Output_Last=0;
float Pid_Output_Last_Last=0;

void KalmanFilter_Init(KalmanFilter *kf, double init_x, double init_P, double Q, double R) {
    kf->x = init_x;
    kf->P = init_P;
    kf->Q = Q;
    kf->R = R;
    kf->K = 0.0;
}


double KalmanFilter_Update(KalmanFilter *kf, double z) {
    // 预测步骤
    double x_prior = kf->x;
    double P_prior = kf->P + kf->Q;
    
    // 更新步骤
    kf->K = P_prior / (P_prior + kf->R);
    kf->x = x_prior + kf->K * (z - x_prior);
    kf->P = (1 - kf->K) * P_prior;
    
    return kf->x;
}


int Pid_Filt(PID_HandleTypeDef *pid){
    return (int)((pid->output+Pid_Output_Last+Pid_Output_Last_Last)/3);
    Pid_Output_Last = pid->output;
    Pid_Output_Last_Last = Pid_Output_Last;
}



// int Pid_Filt(PID_HandleTypeDef *pid){
//     return (int)((pid->output+Pid_Output_Last)/2);
//     Pid_Output_Last = pid->output;
// }

