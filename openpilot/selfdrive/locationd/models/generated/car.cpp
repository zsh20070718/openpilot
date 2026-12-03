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
void err_fun(double *nom_x, double *delta_x, double *out_6163252009361080232) {
   out_6163252009361080232[0] = delta_x[0] + nom_x[0];
   out_6163252009361080232[1] = delta_x[1] + nom_x[1];
   out_6163252009361080232[2] = delta_x[2] + nom_x[2];
   out_6163252009361080232[3] = delta_x[3] + nom_x[3];
   out_6163252009361080232[4] = delta_x[4] + nom_x[4];
   out_6163252009361080232[5] = delta_x[5] + nom_x[5];
   out_6163252009361080232[6] = delta_x[6] + nom_x[6];
   out_6163252009361080232[7] = delta_x[7] + nom_x[7];
   out_6163252009361080232[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7765240516342372848) {
   out_7765240516342372848[0] = -nom_x[0] + true_x[0];
   out_7765240516342372848[1] = -nom_x[1] + true_x[1];
   out_7765240516342372848[2] = -nom_x[2] + true_x[2];
   out_7765240516342372848[3] = -nom_x[3] + true_x[3];
   out_7765240516342372848[4] = -nom_x[4] + true_x[4];
   out_7765240516342372848[5] = -nom_x[5] + true_x[5];
   out_7765240516342372848[6] = -nom_x[6] + true_x[6];
   out_7765240516342372848[7] = -nom_x[7] + true_x[7];
   out_7765240516342372848[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1364826969579564584) {
   out_1364826969579564584[0] = 1.0;
   out_1364826969579564584[1] = 0.0;
   out_1364826969579564584[2] = 0.0;
   out_1364826969579564584[3] = 0.0;
   out_1364826969579564584[4] = 0.0;
   out_1364826969579564584[5] = 0.0;
   out_1364826969579564584[6] = 0.0;
   out_1364826969579564584[7] = 0.0;
   out_1364826969579564584[8] = 0.0;
   out_1364826969579564584[9] = 0.0;
   out_1364826969579564584[10] = 1.0;
   out_1364826969579564584[11] = 0.0;
   out_1364826969579564584[12] = 0.0;
   out_1364826969579564584[13] = 0.0;
   out_1364826969579564584[14] = 0.0;
   out_1364826969579564584[15] = 0.0;
   out_1364826969579564584[16] = 0.0;
   out_1364826969579564584[17] = 0.0;
   out_1364826969579564584[18] = 0.0;
   out_1364826969579564584[19] = 0.0;
   out_1364826969579564584[20] = 1.0;
   out_1364826969579564584[21] = 0.0;
   out_1364826969579564584[22] = 0.0;
   out_1364826969579564584[23] = 0.0;
   out_1364826969579564584[24] = 0.0;
   out_1364826969579564584[25] = 0.0;
   out_1364826969579564584[26] = 0.0;
   out_1364826969579564584[27] = 0.0;
   out_1364826969579564584[28] = 0.0;
   out_1364826969579564584[29] = 0.0;
   out_1364826969579564584[30] = 1.0;
   out_1364826969579564584[31] = 0.0;
   out_1364826969579564584[32] = 0.0;
   out_1364826969579564584[33] = 0.0;
   out_1364826969579564584[34] = 0.0;
   out_1364826969579564584[35] = 0.0;
   out_1364826969579564584[36] = 0.0;
   out_1364826969579564584[37] = 0.0;
   out_1364826969579564584[38] = 0.0;
   out_1364826969579564584[39] = 0.0;
   out_1364826969579564584[40] = 1.0;
   out_1364826969579564584[41] = 0.0;
   out_1364826969579564584[42] = 0.0;
   out_1364826969579564584[43] = 0.0;
   out_1364826969579564584[44] = 0.0;
   out_1364826969579564584[45] = 0.0;
   out_1364826969579564584[46] = 0.0;
   out_1364826969579564584[47] = 0.0;
   out_1364826969579564584[48] = 0.0;
   out_1364826969579564584[49] = 0.0;
   out_1364826969579564584[50] = 1.0;
   out_1364826969579564584[51] = 0.0;
   out_1364826969579564584[52] = 0.0;
   out_1364826969579564584[53] = 0.0;
   out_1364826969579564584[54] = 0.0;
   out_1364826969579564584[55] = 0.0;
   out_1364826969579564584[56] = 0.0;
   out_1364826969579564584[57] = 0.0;
   out_1364826969579564584[58] = 0.0;
   out_1364826969579564584[59] = 0.0;
   out_1364826969579564584[60] = 1.0;
   out_1364826969579564584[61] = 0.0;
   out_1364826969579564584[62] = 0.0;
   out_1364826969579564584[63] = 0.0;
   out_1364826969579564584[64] = 0.0;
   out_1364826969579564584[65] = 0.0;
   out_1364826969579564584[66] = 0.0;
   out_1364826969579564584[67] = 0.0;
   out_1364826969579564584[68] = 0.0;
   out_1364826969579564584[69] = 0.0;
   out_1364826969579564584[70] = 1.0;
   out_1364826969579564584[71] = 0.0;
   out_1364826969579564584[72] = 0.0;
   out_1364826969579564584[73] = 0.0;
   out_1364826969579564584[74] = 0.0;
   out_1364826969579564584[75] = 0.0;
   out_1364826969579564584[76] = 0.0;
   out_1364826969579564584[77] = 0.0;
   out_1364826969579564584[78] = 0.0;
   out_1364826969579564584[79] = 0.0;
   out_1364826969579564584[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8225577786505388790) {
   out_8225577786505388790[0] = state[0];
   out_8225577786505388790[1] = state[1];
   out_8225577786505388790[2] = state[2];
   out_8225577786505388790[3] = state[3];
   out_8225577786505388790[4] = state[4];
   out_8225577786505388790[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8225577786505388790[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8225577786505388790[7] = state[7];
   out_8225577786505388790[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3571898260947511872) {
   out_3571898260947511872[0] = 1;
   out_3571898260947511872[1] = 0;
   out_3571898260947511872[2] = 0;
   out_3571898260947511872[3] = 0;
   out_3571898260947511872[4] = 0;
   out_3571898260947511872[5] = 0;
   out_3571898260947511872[6] = 0;
   out_3571898260947511872[7] = 0;
   out_3571898260947511872[8] = 0;
   out_3571898260947511872[9] = 0;
   out_3571898260947511872[10] = 1;
   out_3571898260947511872[11] = 0;
   out_3571898260947511872[12] = 0;
   out_3571898260947511872[13] = 0;
   out_3571898260947511872[14] = 0;
   out_3571898260947511872[15] = 0;
   out_3571898260947511872[16] = 0;
   out_3571898260947511872[17] = 0;
   out_3571898260947511872[18] = 0;
   out_3571898260947511872[19] = 0;
   out_3571898260947511872[20] = 1;
   out_3571898260947511872[21] = 0;
   out_3571898260947511872[22] = 0;
   out_3571898260947511872[23] = 0;
   out_3571898260947511872[24] = 0;
   out_3571898260947511872[25] = 0;
   out_3571898260947511872[26] = 0;
   out_3571898260947511872[27] = 0;
   out_3571898260947511872[28] = 0;
   out_3571898260947511872[29] = 0;
   out_3571898260947511872[30] = 1;
   out_3571898260947511872[31] = 0;
   out_3571898260947511872[32] = 0;
   out_3571898260947511872[33] = 0;
   out_3571898260947511872[34] = 0;
   out_3571898260947511872[35] = 0;
   out_3571898260947511872[36] = 0;
   out_3571898260947511872[37] = 0;
   out_3571898260947511872[38] = 0;
   out_3571898260947511872[39] = 0;
   out_3571898260947511872[40] = 1;
   out_3571898260947511872[41] = 0;
   out_3571898260947511872[42] = 0;
   out_3571898260947511872[43] = 0;
   out_3571898260947511872[44] = 0;
   out_3571898260947511872[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3571898260947511872[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3571898260947511872[47] = -dt*stiffness_front*state[0]/state[1];
   out_3571898260947511872[48] = -dt*stiffness_front*state[0]/state[1];
   out_3571898260947511872[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3571898260947511872[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3571898260947511872[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3571898260947511872[52] = dt*stiffness_front*state[0]/state[1];
   out_3571898260947511872[53] = -9.8100000000000005*dt;
   out_3571898260947511872[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3571898260947511872[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3571898260947511872[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3571898260947511872[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3571898260947511872[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3571898260947511872[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3571898260947511872[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3571898260947511872[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3571898260947511872[62] = 0;
   out_3571898260947511872[63] = 0;
   out_3571898260947511872[64] = 0;
   out_3571898260947511872[65] = 0;
   out_3571898260947511872[66] = 0;
   out_3571898260947511872[67] = 0;
   out_3571898260947511872[68] = 0;
   out_3571898260947511872[69] = 0;
   out_3571898260947511872[70] = 1;
   out_3571898260947511872[71] = 0;
   out_3571898260947511872[72] = 0;
   out_3571898260947511872[73] = 0;
   out_3571898260947511872[74] = 0;
   out_3571898260947511872[75] = 0;
   out_3571898260947511872[76] = 0;
   out_3571898260947511872[77] = 0;
   out_3571898260947511872[78] = 0;
   out_3571898260947511872[79] = 0;
   out_3571898260947511872[80] = 1;
}
void h_25(double *state, double *unused, double *out_1987268557923501977) {
   out_1987268557923501977[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6159657812507433693) {
   out_6159657812507433693[0] = 0;
   out_6159657812507433693[1] = 0;
   out_6159657812507433693[2] = 0;
   out_6159657812507433693[3] = 0;
   out_6159657812507433693[4] = 0;
   out_6159657812507433693[5] = 0;
   out_6159657812507433693[6] = 1;
   out_6159657812507433693[7] = 0;
   out_6159657812507433693[8] = 0;
}
void h_24(double *state, double *unused, double *out_1917201108878090120) {
   out_1917201108878090120[0] = state[4];
   out_1917201108878090120[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8332307411512933259) {
   out_8332307411512933259[0] = 0;
   out_8332307411512933259[1] = 0;
   out_8332307411512933259[2] = 0;
   out_8332307411512933259[3] = 0;
   out_8332307411512933259[4] = 1;
   out_8332307411512933259[5] = 0;
   out_8332307411512933259[6] = 0;
   out_8332307411512933259[7] = 0;
   out_8332307411512933259[8] = 0;
   out_8332307411512933259[9] = 0;
   out_8332307411512933259[10] = 0;
   out_8332307411512933259[11] = 0;
   out_8332307411512933259[12] = 0;
   out_8332307411512933259[13] = 0;
   out_8332307411512933259[14] = 1;
   out_8332307411512933259[15] = 0;
   out_8332307411512933259[16] = 0;
   out_8332307411512933259[17] = 0;
}
void h_30(double *state, double *unused, double *out_8575096484399797140) {
   out_8575096484399797140[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3641324854000185066) {
   out_3641324854000185066[0] = 0;
   out_3641324854000185066[1] = 0;
   out_3641324854000185066[2] = 0;
   out_3641324854000185066[3] = 0;
   out_3641324854000185066[4] = 1;
   out_3641324854000185066[5] = 0;
   out_3641324854000185066[6] = 0;
   out_3641324854000185066[7] = 0;
   out_3641324854000185066[8] = 0;
}
void h_26(double *state, double *unused, double *out_4529780353423723913) {
   out_4529780353423723913[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8545582942328061699) {
   out_8545582942328061699[0] = 0;
   out_8545582942328061699[1] = 0;
   out_8545582942328061699[2] = 0;
   out_8545582942328061699[3] = 0;
   out_8545582942328061699[4] = 0;
   out_8545582942328061699[5] = 0;
   out_8545582942328061699[6] = 0;
   out_8545582942328061699[7] = 1;
   out_8545582942328061699[8] = 0;
}
void h_27(double *state, double *unused, double *out_6988941825584347622) {
   out_6988941825584347622[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5816088165800609977) {
   out_5816088165800609977[0] = 0;
   out_5816088165800609977[1] = 0;
   out_5816088165800609977[2] = 0;
   out_5816088165800609977[3] = 1;
   out_5816088165800609977[4] = 0;
   out_5816088165800609977[5] = 0;
   out_5816088165800609977[6] = 0;
   out_5816088165800609977[7] = 0;
   out_5816088165800609977[8] = 0;
}
void h_29(double *state, double *unused, double *out_5538310432955464455) {
   out_5538310432955464455[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3131093509685792882) {
   out_3131093509685792882[0] = 0;
   out_3131093509685792882[1] = 1;
   out_3131093509685792882[2] = 0;
   out_3131093509685792882[3] = 0;
   out_3131093509685792882[4] = 0;
   out_3131093509685792882[5] = 0;
   out_3131093509685792882[6] = 0;
   out_3131093509685792882[7] = 0;
   out_3131093509685792882[8] = 0;
}
void h_28(double *state, double *unused, double *out_3808457074813869652) {
   out_3808457074813869652[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8213492526755323456) {
   out_8213492526755323456[0] = 1;
   out_8213492526755323456[1] = 0;
   out_8213492526755323456[2] = 0;
   out_8213492526755323456[3] = 0;
   out_8213492526755323456[4] = 0;
   out_8213492526755323456[5] = 0;
   out_8213492526755323456[6] = 0;
   out_8213492526755323456[7] = 0;
   out_8213492526755323456[8] = 0;
}
void h_31(double *state, double *unused, double *out_1650180970330520373) {
   out_1650180970330520373[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7919374840094710223) {
   out_7919374840094710223[0] = 0;
   out_7919374840094710223[1] = 0;
   out_7919374840094710223[2] = 0;
   out_7919374840094710223[3] = 0;
   out_7919374840094710223[4] = 0;
   out_7919374840094710223[5] = 0;
   out_7919374840094710223[6] = 0;
   out_7919374840094710223[7] = 0;
   out_7919374840094710223[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6163252009361080232) {
  err_fun(nom_x, delta_x, out_6163252009361080232);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7765240516342372848) {
  inv_err_fun(nom_x, true_x, out_7765240516342372848);
}
void car_H_mod_fun(double *state, double *out_1364826969579564584) {
  H_mod_fun(state, out_1364826969579564584);
}
void car_f_fun(double *state, double dt, double *out_8225577786505388790) {
  f_fun(state,  dt, out_8225577786505388790);
}
void car_F_fun(double *state, double dt, double *out_3571898260947511872) {
  F_fun(state,  dt, out_3571898260947511872);
}
void car_h_25(double *state, double *unused, double *out_1987268557923501977) {
  h_25(state, unused, out_1987268557923501977);
}
void car_H_25(double *state, double *unused, double *out_6159657812507433693) {
  H_25(state, unused, out_6159657812507433693);
}
void car_h_24(double *state, double *unused, double *out_1917201108878090120) {
  h_24(state, unused, out_1917201108878090120);
}
void car_H_24(double *state, double *unused, double *out_8332307411512933259) {
  H_24(state, unused, out_8332307411512933259);
}
void car_h_30(double *state, double *unused, double *out_8575096484399797140) {
  h_30(state, unused, out_8575096484399797140);
}
void car_H_30(double *state, double *unused, double *out_3641324854000185066) {
  H_30(state, unused, out_3641324854000185066);
}
void car_h_26(double *state, double *unused, double *out_4529780353423723913) {
  h_26(state, unused, out_4529780353423723913);
}
void car_H_26(double *state, double *unused, double *out_8545582942328061699) {
  H_26(state, unused, out_8545582942328061699);
}
void car_h_27(double *state, double *unused, double *out_6988941825584347622) {
  h_27(state, unused, out_6988941825584347622);
}
void car_H_27(double *state, double *unused, double *out_5816088165800609977) {
  H_27(state, unused, out_5816088165800609977);
}
void car_h_29(double *state, double *unused, double *out_5538310432955464455) {
  h_29(state, unused, out_5538310432955464455);
}
void car_H_29(double *state, double *unused, double *out_3131093509685792882) {
  H_29(state, unused, out_3131093509685792882);
}
void car_h_28(double *state, double *unused, double *out_3808457074813869652) {
  h_28(state, unused, out_3808457074813869652);
}
void car_H_28(double *state, double *unused, double *out_8213492526755323456) {
  H_28(state, unused, out_8213492526755323456);
}
void car_h_31(double *state, double *unused, double *out_1650180970330520373) {
  h_31(state, unused, out_1650180970330520373);
}
void car_H_31(double *state, double *unused, double *out_7919374840094710223) {
  H_31(state, unused, out_7919374840094710223);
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
