#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1580935810834624199);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9071987282294679164);
void pose_H_mod_fun(double *state, double *out_6354661358434590624);
void pose_f_fun(double *state, double dt, double *out_8095278054187689310);
void pose_F_fun(double *state, double dt, double *out_3770709316649208158);
void pose_h_4(double *state, double *unused, double *out_5216344692729100137);
void pose_H_4(double *state, double *unused, double *out_5299148808097034899);
void pose_h_10(double *state, double *unused, double *out_554562371917198124);
void pose_H_10(double *state, double *unused, double *out_1593987445396403291);
void pose_h_13(double *state, double *unused, double *out_4950902120424560282);
void pose_H_13(double *state, double *unused, double *out_1465393344794510875);
void pose_h_14(double *state, double *unused, double *out_3014631028434448447);
void pose_H_14(double *state, double *unused, double *out_2216360375801662603);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}