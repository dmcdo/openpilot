#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_6271189656317246280);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6433858960034572593);
void car_H_mod_fun(double *state, double *out_7637140217932628069);
void car_f_fun(double *state, double dt, double *out_1906988367213554534);
void car_F_fun(double *state, double dt, double *out_7017497222690064892);
void car_h_25(double *state, double *unused, double *out_8835429561654640393);
void car_H_25(double *state, double *unused, double *out_4114159567943136392);
void car_h_24(double *state, double *unused, double *out_9138703725448962253);
void car_H_24(double *state, double *unused, double *out_8860668894909645426);
void car_h_30(double *state, double *unused, double *out_9110623623939146282);
void car_H_30(double *state, double *unused, double *out_2802530773548480363);
void car_h_26(double *state, double *unused, double *out_2937078932356556188);
void car_H_26(double *state, double *unused, double *out_7855662886817192616);
void car_h_27(double *state, double *unused, double *out_4609641244394065578);
void car_H_27(double *state, double *unused, double *out_627767461748055452);
void car_h_29(double *state, double *unused, double *out_6073837572494813597);
void car_H_29(double *state, double *unused, double *out_3312762117862872547);
void car_h_28(double *state, double *unused, double *out_8495235593429455475);
void car_H_28(double *state, double *unused, double *out_1769636899206658027);
void car_h_31(double *state, double *unused, double *out_5197980033400618043);
void car_H_31(double *state, double *unused, double *out_4083513606066175964);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}