#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4945930081934695870);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2374596305757551912);
void pose_H_mod_fun(double *state, double *out_3153056659412666736);
void pose_f_fun(double *state, double dt, double *out_7153800947270122603);
void pose_F_fun(double *state, double dt, double *out_4850202238034264085);
void pose_h_4(double *state, double *unused, double *out_4636926919643642813);
void pose_H_4(double *state, double *unused, double *out_4397217264301452827);
void pose_h_10(double *state, double *unused, double *out_5938657236540492159);
void pose_H_10(double *state, double *unused, double *out_4739378725964853600);
void pose_h_13(double *state, double *unused, double *out_6396932730465810687);
void pose_H_13(double *state, double *unused, double *out_1184943438969120026);
void pose_h_14(double *state, double *unused, double *out_693252752994661621);
void pose_H_14(double *state, double *unused, double *out_433976407961968298);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}