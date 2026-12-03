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
void car_err_fun(double *nom_x, double *delta_x, double *out_6163252009361080232);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7765240516342372848);
void car_H_mod_fun(double *state, double *out_1364826969579564584);
void car_f_fun(double *state, double dt, double *out_8225577786505388790);
void car_F_fun(double *state, double dt, double *out_3571898260947511872);
void car_h_25(double *state, double *unused, double *out_1987268557923501977);
void car_H_25(double *state, double *unused, double *out_6159657812507433693);
void car_h_24(double *state, double *unused, double *out_1917201108878090120);
void car_H_24(double *state, double *unused, double *out_8332307411512933259);
void car_h_30(double *state, double *unused, double *out_8575096484399797140);
void car_H_30(double *state, double *unused, double *out_3641324854000185066);
void car_h_26(double *state, double *unused, double *out_4529780353423723913);
void car_H_26(double *state, double *unused, double *out_8545582942328061699);
void car_h_27(double *state, double *unused, double *out_6988941825584347622);
void car_H_27(double *state, double *unused, double *out_5816088165800609977);
void car_h_29(double *state, double *unused, double *out_5538310432955464455);
void car_H_29(double *state, double *unused, double *out_3131093509685792882);
void car_h_28(double *state, double *unused, double *out_3808457074813869652);
void car_H_28(double *state, double *unused, double *out_8213492526755323456);
void car_h_31(double *state, double *unused, double *out_1650180970330520373);
void car_H_31(double *state, double *unused, double *out_7919374840094710223);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}