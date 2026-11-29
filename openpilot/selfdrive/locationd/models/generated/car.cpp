#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6271189656317246280) {
   out_6271189656317246280[0] = delta_x[0] + nom_x[0];
   out_6271189656317246280[1] = delta_x[1] + nom_x[1];
   out_6271189656317246280[2] = delta_x[2] + nom_x[2];
   out_6271189656317246280[3] = delta_x[3] + nom_x[3];
   out_6271189656317246280[4] = delta_x[4] + nom_x[4];
   out_6271189656317246280[5] = delta_x[5] + nom_x[5];
   out_6271189656317246280[6] = delta_x[6] + nom_x[6];
   out_6271189656317246280[7] = delta_x[7] + nom_x[7];
   out_6271189656317246280[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6433858960034572593) {
   out_6433858960034572593[0] = -nom_x[0] + true_x[0];
   out_6433858960034572593[1] = -nom_x[1] + true_x[1];
   out_6433858960034572593[2] = -nom_x[2] + true_x[2];
   out_6433858960034572593[3] = -nom_x[3] + true_x[3];
   out_6433858960034572593[4] = -nom_x[4] + true_x[4];
   out_6433858960034572593[5] = -nom_x[5] + true_x[5];
   out_6433858960034572593[6] = -nom_x[6] + true_x[6];
   out_6433858960034572593[7] = -nom_x[7] + true_x[7];
   out_6433858960034572593[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7637140217932628069) {
   out_7637140217932628069[0] = 1.0;
   out_7637140217932628069[1] = 0.0;
   out_7637140217932628069[2] = 0.0;
   out_7637140217932628069[3] = 0.0;
   out_7637140217932628069[4] = 0.0;
   out_7637140217932628069[5] = 0.0;
   out_7637140217932628069[6] = 0.0;
   out_7637140217932628069[7] = 0.0;
   out_7637140217932628069[8] = 0.0;
   out_7637140217932628069[9] = 0.0;
   out_7637140217932628069[10] = 1.0;
   out_7637140217932628069[11] = 0.0;
   out_7637140217932628069[12] = 0.0;
   out_7637140217932628069[13] = 0.0;
   out_7637140217932628069[14] = 0.0;
   out_7637140217932628069[15] = 0.0;
   out_7637140217932628069[16] = 0.0;
   out_7637140217932628069[17] = 0.0;
   out_7637140217932628069[18] = 0.0;
   out_7637140217932628069[19] = 0.0;
   out_7637140217932628069[20] = 1.0;
   out_7637140217932628069[21] = 0.0;
   out_7637140217932628069[22] = 0.0;
   out_7637140217932628069[23] = 0.0;
   out_7637140217932628069[24] = 0.0;
   out_7637140217932628069[25] = 0.0;
   out_7637140217932628069[26] = 0.0;
   out_7637140217932628069[27] = 0.0;
   out_7637140217932628069[28] = 0.0;
   out_7637140217932628069[29] = 0.0;
   out_7637140217932628069[30] = 1.0;
   out_7637140217932628069[31] = 0.0;
   out_7637140217932628069[32] = 0.0;
   out_7637140217932628069[33] = 0.0;
   out_7637140217932628069[34] = 0.0;
   out_7637140217932628069[35] = 0.0;
   out_7637140217932628069[36] = 0.0;
   out_7637140217932628069[37] = 0.0;
   out_7637140217932628069[38] = 0.0;
   out_7637140217932628069[39] = 0.0;
   out_7637140217932628069[40] = 1.0;
   out_7637140217932628069[41] = 0.0;
   out_7637140217932628069[42] = 0.0;
   out_7637140217932628069[43] = 0.0;
   out_7637140217932628069[44] = 0.0;
   out_7637140217932628069[45] = 0.0;
   out_7637140217932628069[46] = 0.0;
   out_7637140217932628069[47] = 0.0;
   out_7637140217932628069[48] = 0.0;
   out_7637140217932628069[49] = 0.0;
   out_7637140217932628069[50] = 1.0;
   out_7637140217932628069[51] = 0.0;
   out_7637140217932628069[52] = 0.0;
   out_7637140217932628069[53] = 0.0;
   out_7637140217932628069[54] = 0.0;
   out_7637140217932628069[55] = 0.0;
   out_7637140217932628069[56] = 0.0;
   out_7637140217932628069[57] = 0.0;
   out_7637140217932628069[58] = 0.0;
   out_7637140217932628069[59] = 0.0;
   out_7637140217932628069[60] = 1.0;
   out_7637140217932628069[61] = 0.0;
   out_7637140217932628069[62] = 0.0;
   out_7637140217932628069[63] = 0.0;
   out_7637140217932628069[64] = 0.0;
   out_7637140217932628069[65] = 0.0;
   out_7637140217932628069[66] = 0.0;
   out_7637140217932628069[67] = 0.0;
   out_7637140217932628069[68] = 0.0;
   out_7637140217932628069[69] = 0.0;
   out_7637140217932628069[70] = 1.0;
   out_7637140217932628069[71] = 0.0;
   out_7637140217932628069[72] = 0.0;
   out_7637140217932628069[73] = 0.0;
   out_7637140217932628069[74] = 0.0;
   out_7637140217932628069[75] = 0.0;
   out_7637140217932628069[76] = 0.0;
   out_7637140217932628069[77] = 0.0;
   out_7637140217932628069[78] = 0.0;
   out_7637140217932628069[79] = 0.0;
   out_7637140217932628069[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1906988367213554534) {
   out_1906988367213554534[0] = state[0];
   out_1906988367213554534[1] = state[1];
   out_1906988367213554534[2] = state[2];
   out_1906988367213554534[3] = state[3];
   out_1906988367213554534[4] = state[4];
   out_1906988367213554534[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1906988367213554534[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1906988367213554534[7] = state[7];
   out_1906988367213554534[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7017497222690064892) {
   out_7017497222690064892[0] = 1;
   out_7017497222690064892[1] = 0;
   out_7017497222690064892[2] = 0;
   out_7017497222690064892[3] = 0;
   out_7017497222690064892[4] = 0;
   out_7017497222690064892[5] = 0;
   out_7017497222690064892[6] = 0;
   out_7017497222690064892[7] = 0;
   out_7017497222690064892[8] = 0;
   out_7017497222690064892[9] = 0;
   out_7017497222690064892[10] = 1;
   out_7017497222690064892[11] = 0;
   out_7017497222690064892[12] = 0;
   out_7017497222690064892[13] = 0;
   out_7017497222690064892[14] = 0;
   out_7017497222690064892[15] = 0;
   out_7017497222690064892[16] = 0;
   out_7017497222690064892[17] = 0;
   out_7017497222690064892[18] = 0;
   out_7017497222690064892[19] = 0;
   out_7017497222690064892[20] = 1;
   out_7017497222690064892[21] = 0;
   out_7017497222690064892[22] = 0;
   out_7017497222690064892[23] = 0;
   out_7017497222690064892[24] = 0;
   out_7017497222690064892[25] = 0;
   out_7017497222690064892[26] = 0;
   out_7017497222690064892[27] = 0;
   out_7017497222690064892[28] = 0;
   out_7017497222690064892[29] = 0;
   out_7017497222690064892[30] = 1;
   out_7017497222690064892[31] = 0;
   out_7017497222690064892[32] = 0;
   out_7017497222690064892[33] = 0;
   out_7017497222690064892[34] = 0;
   out_7017497222690064892[35] = 0;
   out_7017497222690064892[36] = 0;
   out_7017497222690064892[37] = 0;
   out_7017497222690064892[38] = 0;
   out_7017497222690064892[39] = 0;
   out_7017497222690064892[40] = 1;
   out_7017497222690064892[41] = 0;
   out_7017497222690064892[42] = 0;
   out_7017497222690064892[43] = 0;
   out_7017497222690064892[44] = 0;
   out_7017497222690064892[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7017497222690064892[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7017497222690064892[47] = -dt*stiffness_front*state[0]/state[1];
   out_7017497222690064892[48] = -dt*stiffness_front*state[0]/state[1];
   out_7017497222690064892[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7017497222690064892[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7017497222690064892[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7017497222690064892[52] = dt*stiffness_front*state[0]/state[1];
   out_7017497222690064892[53] = -9.8100000000000005*dt;
   out_7017497222690064892[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7017497222690064892[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7017497222690064892[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7017497222690064892[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7017497222690064892[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7017497222690064892[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7017497222690064892[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7017497222690064892[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7017497222690064892[62] = 0;
   out_7017497222690064892[63] = 0;
   out_7017497222690064892[64] = 0;
   out_7017497222690064892[65] = 0;
   out_7017497222690064892[66] = 0;
   out_7017497222690064892[67] = 0;
   out_7017497222690064892[68] = 0;
   out_7017497222690064892[69] = 0;
   out_7017497222690064892[70] = 1;
   out_7017497222690064892[71] = 0;
   out_7017497222690064892[72] = 0;
   out_7017497222690064892[73] = 0;
   out_7017497222690064892[74] = 0;
   out_7017497222690064892[75] = 0;
   out_7017497222690064892[76] = 0;
   out_7017497222690064892[77] = 0;
   out_7017497222690064892[78] = 0;
   out_7017497222690064892[79] = 0;
   out_7017497222690064892[80] = 1;
}
void h_25(double *state, double *unused, double *out_8835429561654640393) {
   out_8835429561654640393[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4114159567943136392) {
   out_4114159567943136392[0] = 0;
   out_4114159567943136392[1] = 0;
   out_4114159567943136392[2] = 0;
   out_4114159567943136392[3] = 0;
   out_4114159567943136392[4] = 0;
   out_4114159567943136392[5] = 0;
   out_4114159567943136392[6] = 1;
   out_4114159567943136392[7] = 0;
   out_4114159567943136392[8] = 0;
}
void h_24(double *state, double *unused, double *out_9138703725448962253) {
   out_9138703725448962253[0] = state[4];
   out_9138703725448962253[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8860668894909645426) {
   out_8860668894909645426[0] = 0;
   out_8860668894909645426[1] = 0;
   out_8860668894909645426[2] = 0;
   out_8860668894909645426[3] = 0;
   out_8860668894909645426[4] = 1;
   out_8860668894909645426[5] = 0;
   out_8860668894909645426[6] = 0;
   out_8860668894909645426[7] = 0;
   out_8860668894909645426[8] = 0;
   out_8860668894909645426[9] = 0;
   out_8860668894909645426[10] = 0;
   out_8860668894909645426[11] = 0;
   out_8860668894909645426[12] = 0;
   out_8860668894909645426[13] = 0;
   out_8860668894909645426[14] = 1;
   out_8860668894909645426[15] = 0;
   out_8860668894909645426[16] = 0;
   out_8860668894909645426[17] = 0;
}
void h_30(double *state, double *unused, double *out_9110623623939146282) {
   out_9110623623939146282[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2802530773548480363) {
   out_2802530773548480363[0] = 0;
   out_2802530773548480363[1] = 0;
   out_2802530773548480363[2] = 0;
   out_2802530773548480363[3] = 0;
   out_2802530773548480363[4] = 1;
   out_2802530773548480363[5] = 0;
   out_2802530773548480363[6] = 0;
   out_2802530773548480363[7] = 0;
   out_2802530773548480363[8] = 0;
}
void h_26(double *state, double *unused, double *out_2937078932356556188) {
   out_2937078932356556188[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7855662886817192616) {
   out_7855662886817192616[0] = 0;
   out_7855662886817192616[1] = 0;
   out_7855662886817192616[2] = 0;
   out_7855662886817192616[3] = 0;
   out_7855662886817192616[4] = 0;
   out_7855662886817192616[5] = 0;
   out_7855662886817192616[6] = 0;
   out_7855662886817192616[7] = 1;
   out_7855662886817192616[8] = 0;
}
void h_27(double *state, double *unused, double *out_4609641244394065578) {
   out_4609641244394065578[0] = state[3];
}
void H_27(double *state, double *unused, double *out_627767461748055452) {
   out_627767461748055452[0] = 0;
   out_627767461748055452[1] = 0;
   out_627767461748055452[2] = 0;
   out_627767461748055452[3] = 1;
   out_627767461748055452[4] = 0;
   out_627767461748055452[5] = 0;
   out_627767461748055452[6] = 0;
   out_627767461748055452[7] = 0;
   out_627767461748055452[8] = 0;
}
void h_29(double *state, double *unused, double *out_6073837572494813597) {
   out_6073837572494813597[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3312762117862872547) {
   out_3312762117862872547[0] = 0;
   out_3312762117862872547[1] = 1;
   out_3312762117862872547[2] = 0;
   out_3312762117862872547[3] = 0;
   out_3312762117862872547[4] = 0;
   out_3312762117862872547[5] = 0;
   out_3312762117862872547[6] = 0;
   out_3312762117862872547[7] = 0;
   out_3312762117862872547[8] = 0;
}
void h_28(double *state, double *unused, double *out_8495235593429455475) {
   out_8495235593429455475[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1769636899206658027) {
   out_1769636899206658027[0] = 1;
   out_1769636899206658027[1] = 0;
   out_1769636899206658027[2] = 0;
   out_1769636899206658027[3] = 0;
   out_1769636899206658027[4] = 0;
   out_1769636899206658027[5] = 0;
   out_1769636899206658027[6] = 0;
   out_1769636899206658027[7] = 0;
   out_1769636899206658027[8] = 0;
}
void h_31(double *state, double *unused, double *out_5197980033400618043) {
   out_5197980033400618043[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4083513606066175964) {
   out_4083513606066175964[0] = 0;
   out_4083513606066175964[1] = 0;
   out_4083513606066175964[2] = 0;
   out_4083513606066175964[3] = 0;
   out_4083513606066175964[4] = 0;
   out_4083513606066175964[5] = 0;
   out_4083513606066175964[6] = 0;
   out_4083513606066175964[7] = 0;
   out_4083513606066175964[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_6271189656317246280) {
  err_fun(nom_x, delta_x, out_6271189656317246280);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6433858960034572593) {
  inv_err_fun(nom_x, true_x, out_6433858960034572593);
}
void car_H_mod_fun(double *state, double *out_7637140217932628069) {
  H_mod_fun(state, out_7637140217932628069);
}
void car_f_fun(double *state, double dt, double *out_1906988367213554534) {
  f_fun(state,  dt, out_1906988367213554534);
}
void car_F_fun(double *state, double dt, double *out_7017497222690064892) {
  F_fun(state,  dt, out_7017497222690064892);
}
void car_h_25(double *state, double *unused, double *out_8835429561654640393) {
  h_25(state, unused, out_8835429561654640393);
}
void car_H_25(double *state, double *unused, double *out_4114159567943136392) {
  H_25(state, unused, out_4114159567943136392);
}
void car_h_24(double *state, double *unused, double *out_9138703725448962253) {
  h_24(state, unused, out_9138703725448962253);
}
void car_H_24(double *state, double *unused, double *out_8860668894909645426) {
  H_24(state, unused, out_8860668894909645426);
}
void car_h_30(double *state, double *unused, double *out_9110623623939146282) {
  h_30(state, unused, out_9110623623939146282);
}
void car_H_30(double *state, double *unused, double *out_2802530773548480363) {
  H_30(state, unused, out_2802530773548480363);
}
void car_h_26(double *state, double *unused, double *out_2937078932356556188) {
  h_26(state, unused, out_2937078932356556188);
}
void car_H_26(double *state, double *unused, double *out_7855662886817192616) {
  H_26(state, unused, out_7855662886817192616);
}
void car_h_27(double *state, double *unused, double *out_4609641244394065578) {
  h_27(state, unused, out_4609641244394065578);
}
void car_H_27(double *state, double *unused, double *out_627767461748055452) {
  H_27(state, unused, out_627767461748055452);
}
void car_h_29(double *state, double *unused, double *out_6073837572494813597) {
  h_29(state, unused, out_6073837572494813597);
}
void car_H_29(double *state, double *unused, double *out_3312762117862872547) {
  H_29(state, unused, out_3312762117862872547);
}
void car_h_28(double *state, double *unused, double *out_8495235593429455475) {
  h_28(state, unused, out_8495235593429455475);
}
void car_H_28(double *state, double *unused, double *out_1769636899206658027) {
  H_28(state, unused, out_1769636899206658027);
}
void car_h_31(double *state, double *unused, double *out_5197980033400618043) {
  h_31(state, unused, out_5197980033400618043);
}
void car_H_31(double *state, double *unused, double *out_4083513606066175964) {
  H_31(state, unused, out_4083513606066175964);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
