#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_1580935810834624199) {
   out_1580935810834624199[0] = delta_x[0] + nom_x[0];
   out_1580935810834624199[1] = delta_x[1] + nom_x[1];
   out_1580935810834624199[2] = delta_x[2] + nom_x[2];
   out_1580935810834624199[3] = delta_x[3] + nom_x[3];
   out_1580935810834624199[4] = delta_x[4] + nom_x[4];
   out_1580935810834624199[5] = delta_x[5] + nom_x[5];
   out_1580935810834624199[6] = delta_x[6] + nom_x[6];
   out_1580935810834624199[7] = delta_x[7] + nom_x[7];
   out_1580935810834624199[8] = delta_x[8] + nom_x[8];
   out_1580935810834624199[9] = delta_x[9] + nom_x[9];
   out_1580935810834624199[10] = delta_x[10] + nom_x[10];
   out_1580935810834624199[11] = delta_x[11] + nom_x[11];
   out_1580935810834624199[12] = delta_x[12] + nom_x[12];
   out_1580935810834624199[13] = delta_x[13] + nom_x[13];
   out_1580935810834624199[14] = delta_x[14] + nom_x[14];
   out_1580935810834624199[15] = delta_x[15] + nom_x[15];
   out_1580935810834624199[16] = delta_x[16] + nom_x[16];
   out_1580935810834624199[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9071987282294679164) {
   out_9071987282294679164[0] = -nom_x[0] + true_x[0];
   out_9071987282294679164[1] = -nom_x[1] + true_x[1];
   out_9071987282294679164[2] = -nom_x[2] + true_x[2];
   out_9071987282294679164[3] = -nom_x[3] + true_x[3];
   out_9071987282294679164[4] = -nom_x[4] + true_x[4];
   out_9071987282294679164[5] = -nom_x[5] + true_x[5];
   out_9071987282294679164[6] = -nom_x[6] + true_x[6];
   out_9071987282294679164[7] = -nom_x[7] + true_x[7];
   out_9071987282294679164[8] = -nom_x[8] + true_x[8];
   out_9071987282294679164[9] = -nom_x[9] + true_x[9];
   out_9071987282294679164[10] = -nom_x[10] + true_x[10];
   out_9071987282294679164[11] = -nom_x[11] + true_x[11];
   out_9071987282294679164[12] = -nom_x[12] + true_x[12];
   out_9071987282294679164[13] = -nom_x[13] + true_x[13];
   out_9071987282294679164[14] = -nom_x[14] + true_x[14];
   out_9071987282294679164[15] = -nom_x[15] + true_x[15];
   out_9071987282294679164[16] = -nom_x[16] + true_x[16];
   out_9071987282294679164[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6354661358434590624) {
   out_6354661358434590624[0] = 1.0;
   out_6354661358434590624[1] = 0.0;
   out_6354661358434590624[2] = 0.0;
   out_6354661358434590624[3] = 0.0;
   out_6354661358434590624[4] = 0.0;
   out_6354661358434590624[5] = 0.0;
   out_6354661358434590624[6] = 0.0;
   out_6354661358434590624[7] = 0.0;
   out_6354661358434590624[8] = 0.0;
   out_6354661358434590624[9] = 0.0;
   out_6354661358434590624[10] = 0.0;
   out_6354661358434590624[11] = 0.0;
   out_6354661358434590624[12] = 0.0;
   out_6354661358434590624[13] = 0.0;
   out_6354661358434590624[14] = 0.0;
   out_6354661358434590624[15] = 0.0;
   out_6354661358434590624[16] = 0.0;
   out_6354661358434590624[17] = 0.0;
   out_6354661358434590624[18] = 0.0;
   out_6354661358434590624[19] = 1.0;
   out_6354661358434590624[20] = 0.0;
   out_6354661358434590624[21] = 0.0;
   out_6354661358434590624[22] = 0.0;
   out_6354661358434590624[23] = 0.0;
   out_6354661358434590624[24] = 0.0;
   out_6354661358434590624[25] = 0.0;
   out_6354661358434590624[26] = 0.0;
   out_6354661358434590624[27] = 0.0;
   out_6354661358434590624[28] = 0.0;
   out_6354661358434590624[29] = 0.0;
   out_6354661358434590624[30] = 0.0;
   out_6354661358434590624[31] = 0.0;
   out_6354661358434590624[32] = 0.0;
   out_6354661358434590624[33] = 0.0;
   out_6354661358434590624[34] = 0.0;
   out_6354661358434590624[35] = 0.0;
   out_6354661358434590624[36] = 0.0;
   out_6354661358434590624[37] = 0.0;
   out_6354661358434590624[38] = 1.0;
   out_6354661358434590624[39] = 0.0;
   out_6354661358434590624[40] = 0.0;
   out_6354661358434590624[41] = 0.0;
   out_6354661358434590624[42] = 0.0;
   out_6354661358434590624[43] = 0.0;
   out_6354661358434590624[44] = 0.0;
   out_6354661358434590624[45] = 0.0;
   out_6354661358434590624[46] = 0.0;
   out_6354661358434590624[47] = 0.0;
   out_6354661358434590624[48] = 0.0;
   out_6354661358434590624[49] = 0.0;
   out_6354661358434590624[50] = 0.0;
   out_6354661358434590624[51] = 0.0;
   out_6354661358434590624[52] = 0.0;
   out_6354661358434590624[53] = 0.0;
   out_6354661358434590624[54] = 0.0;
   out_6354661358434590624[55] = 0.0;
   out_6354661358434590624[56] = 0.0;
   out_6354661358434590624[57] = 1.0;
   out_6354661358434590624[58] = 0.0;
   out_6354661358434590624[59] = 0.0;
   out_6354661358434590624[60] = 0.0;
   out_6354661358434590624[61] = 0.0;
   out_6354661358434590624[62] = 0.0;
   out_6354661358434590624[63] = 0.0;
   out_6354661358434590624[64] = 0.0;
   out_6354661358434590624[65] = 0.0;
   out_6354661358434590624[66] = 0.0;
   out_6354661358434590624[67] = 0.0;
   out_6354661358434590624[68] = 0.0;
   out_6354661358434590624[69] = 0.0;
   out_6354661358434590624[70] = 0.0;
   out_6354661358434590624[71] = 0.0;
   out_6354661358434590624[72] = 0.0;
   out_6354661358434590624[73] = 0.0;
   out_6354661358434590624[74] = 0.0;
   out_6354661358434590624[75] = 0.0;
   out_6354661358434590624[76] = 1.0;
   out_6354661358434590624[77] = 0.0;
   out_6354661358434590624[78] = 0.0;
   out_6354661358434590624[79] = 0.0;
   out_6354661358434590624[80] = 0.0;
   out_6354661358434590624[81] = 0.0;
   out_6354661358434590624[82] = 0.0;
   out_6354661358434590624[83] = 0.0;
   out_6354661358434590624[84] = 0.0;
   out_6354661358434590624[85] = 0.0;
   out_6354661358434590624[86] = 0.0;
   out_6354661358434590624[87] = 0.0;
   out_6354661358434590624[88] = 0.0;
   out_6354661358434590624[89] = 0.0;
   out_6354661358434590624[90] = 0.0;
   out_6354661358434590624[91] = 0.0;
   out_6354661358434590624[92] = 0.0;
   out_6354661358434590624[93] = 0.0;
   out_6354661358434590624[94] = 0.0;
   out_6354661358434590624[95] = 1.0;
   out_6354661358434590624[96] = 0.0;
   out_6354661358434590624[97] = 0.0;
   out_6354661358434590624[98] = 0.0;
   out_6354661358434590624[99] = 0.0;
   out_6354661358434590624[100] = 0.0;
   out_6354661358434590624[101] = 0.0;
   out_6354661358434590624[102] = 0.0;
   out_6354661358434590624[103] = 0.0;
   out_6354661358434590624[104] = 0.0;
   out_6354661358434590624[105] = 0.0;
   out_6354661358434590624[106] = 0.0;
   out_6354661358434590624[107] = 0.0;
   out_6354661358434590624[108] = 0.0;
   out_6354661358434590624[109] = 0.0;
   out_6354661358434590624[110] = 0.0;
   out_6354661358434590624[111] = 0.0;
   out_6354661358434590624[112] = 0.0;
   out_6354661358434590624[113] = 0.0;
   out_6354661358434590624[114] = 1.0;
   out_6354661358434590624[115] = 0.0;
   out_6354661358434590624[116] = 0.0;
   out_6354661358434590624[117] = 0.0;
   out_6354661358434590624[118] = 0.0;
   out_6354661358434590624[119] = 0.0;
   out_6354661358434590624[120] = 0.0;
   out_6354661358434590624[121] = 0.0;
   out_6354661358434590624[122] = 0.0;
   out_6354661358434590624[123] = 0.0;
   out_6354661358434590624[124] = 0.0;
   out_6354661358434590624[125] = 0.0;
   out_6354661358434590624[126] = 0.0;
   out_6354661358434590624[127] = 0.0;
   out_6354661358434590624[128] = 0.0;
   out_6354661358434590624[129] = 0.0;
   out_6354661358434590624[130] = 0.0;
   out_6354661358434590624[131] = 0.0;
   out_6354661358434590624[132] = 0.0;
   out_6354661358434590624[133] = 1.0;
   out_6354661358434590624[134] = 0.0;
   out_6354661358434590624[135] = 0.0;
   out_6354661358434590624[136] = 0.0;
   out_6354661358434590624[137] = 0.0;
   out_6354661358434590624[138] = 0.0;
   out_6354661358434590624[139] = 0.0;
   out_6354661358434590624[140] = 0.0;
   out_6354661358434590624[141] = 0.0;
   out_6354661358434590624[142] = 0.0;
   out_6354661358434590624[143] = 0.0;
   out_6354661358434590624[144] = 0.0;
   out_6354661358434590624[145] = 0.0;
   out_6354661358434590624[146] = 0.0;
   out_6354661358434590624[147] = 0.0;
   out_6354661358434590624[148] = 0.0;
   out_6354661358434590624[149] = 0.0;
   out_6354661358434590624[150] = 0.0;
   out_6354661358434590624[151] = 0.0;
   out_6354661358434590624[152] = 1.0;
   out_6354661358434590624[153] = 0.0;
   out_6354661358434590624[154] = 0.0;
   out_6354661358434590624[155] = 0.0;
   out_6354661358434590624[156] = 0.0;
   out_6354661358434590624[157] = 0.0;
   out_6354661358434590624[158] = 0.0;
   out_6354661358434590624[159] = 0.0;
   out_6354661358434590624[160] = 0.0;
   out_6354661358434590624[161] = 0.0;
   out_6354661358434590624[162] = 0.0;
   out_6354661358434590624[163] = 0.0;
   out_6354661358434590624[164] = 0.0;
   out_6354661358434590624[165] = 0.0;
   out_6354661358434590624[166] = 0.0;
   out_6354661358434590624[167] = 0.0;
   out_6354661358434590624[168] = 0.0;
   out_6354661358434590624[169] = 0.0;
   out_6354661358434590624[170] = 0.0;
   out_6354661358434590624[171] = 1.0;
   out_6354661358434590624[172] = 0.0;
   out_6354661358434590624[173] = 0.0;
   out_6354661358434590624[174] = 0.0;
   out_6354661358434590624[175] = 0.0;
   out_6354661358434590624[176] = 0.0;
   out_6354661358434590624[177] = 0.0;
   out_6354661358434590624[178] = 0.0;
   out_6354661358434590624[179] = 0.0;
   out_6354661358434590624[180] = 0.0;
   out_6354661358434590624[181] = 0.0;
   out_6354661358434590624[182] = 0.0;
   out_6354661358434590624[183] = 0.0;
   out_6354661358434590624[184] = 0.0;
   out_6354661358434590624[185] = 0.0;
   out_6354661358434590624[186] = 0.0;
   out_6354661358434590624[187] = 0.0;
   out_6354661358434590624[188] = 0.0;
   out_6354661358434590624[189] = 0.0;
   out_6354661358434590624[190] = 1.0;
   out_6354661358434590624[191] = 0.0;
   out_6354661358434590624[192] = 0.0;
   out_6354661358434590624[193] = 0.0;
   out_6354661358434590624[194] = 0.0;
   out_6354661358434590624[195] = 0.0;
   out_6354661358434590624[196] = 0.0;
   out_6354661358434590624[197] = 0.0;
   out_6354661358434590624[198] = 0.0;
   out_6354661358434590624[199] = 0.0;
   out_6354661358434590624[200] = 0.0;
   out_6354661358434590624[201] = 0.0;
   out_6354661358434590624[202] = 0.0;
   out_6354661358434590624[203] = 0.0;
   out_6354661358434590624[204] = 0.0;
   out_6354661358434590624[205] = 0.0;
   out_6354661358434590624[206] = 0.0;
   out_6354661358434590624[207] = 0.0;
   out_6354661358434590624[208] = 0.0;
   out_6354661358434590624[209] = 1.0;
   out_6354661358434590624[210] = 0.0;
   out_6354661358434590624[211] = 0.0;
   out_6354661358434590624[212] = 0.0;
   out_6354661358434590624[213] = 0.0;
   out_6354661358434590624[214] = 0.0;
   out_6354661358434590624[215] = 0.0;
   out_6354661358434590624[216] = 0.0;
   out_6354661358434590624[217] = 0.0;
   out_6354661358434590624[218] = 0.0;
   out_6354661358434590624[219] = 0.0;
   out_6354661358434590624[220] = 0.0;
   out_6354661358434590624[221] = 0.0;
   out_6354661358434590624[222] = 0.0;
   out_6354661358434590624[223] = 0.0;
   out_6354661358434590624[224] = 0.0;
   out_6354661358434590624[225] = 0.0;
   out_6354661358434590624[226] = 0.0;
   out_6354661358434590624[227] = 0.0;
   out_6354661358434590624[228] = 1.0;
   out_6354661358434590624[229] = 0.0;
   out_6354661358434590624[230] = 0.0;
   out_6354661358434590624[231] = 0.0;
   out_6354661358434590624[232] = 0.0;
   out_6354661358434590624[233] = 0.0;
   out_6354661358434590624[234] = 0.0;
   out_6354661358434590624[235] = 0.0;
   out_6354661358434590624[236] = 0.0;
   out_6354661358434590624[237] = 0.0;
   out_6354661358434590624[238] = 0.0;
   out_6354661358434590624[239] = 0.0;
   out_6354661358434590624[240] = 0.0;
   out_6354661358434590624[241] = 0.0;
   out_6354661358434590624[242] = 0.0;
   out_6354661358434590624[243] = 0.0;
   out_6354661358434590624[244] = 0.0;
   out_6354661358434590624[245] = 0.0;
   out_6354661358434590624[246] = 0.0;
   out_6354661358434590624[247] = 1.0;
   out_6354661358434590624[248] = 0.0;
   out_6354661358434590624[249] = 0.0;
   out_6354661358434590624[250] = 0.0;
   out_6354661358434590624[251] = 0.0;
   out_6354661358434590624[252] = 0.0;
   out_6354661358434590624[253] = 0.0;
   out_6354661358434590624[254] = 0.0;
   out_6354661358434590624[255] = 0.0;
   out_6354661358434590624[256] = 0.0;
   out_6354661358434590624[257] = 0.0;
   out_6354661358434590624[258] = 0.0;
   out_6354661358434590624[259] = 0.0;
   out_6354661358434590624[260] = 0.0;
   out_6354661358434590624[261] = 0.0;
   out_6354661358434590624[262] = 0.0;
   out_6354661358434590624[263] = 0.0;
   out_6354661358434590624[264] = 0.0;
   out_6354661358434590624[265] = 0.0;
   out_6354661358434590624[266] = 1.0;
   out_6354661358434590624[267] = 0.0;
   out_6354661358434590624[268] = 0.0;
   out_6354661358434590624[269] = 0.0;
   out_6354661358434590624[270] = 0.0;
   out_6354661358434590624[271] = 0.0;
   out_6354661358434590624[272] = 0.0;
   out_6354661358434590624[273] = 0.0;
   out_6354661358434590624[274] = 0.0;
   out_6354661358434590624[275] = 0.0;
   out_6354661358434590624[276] = 0.0;
   out_6354661358434590624[277] = 0.0;
   out_6354661358434590624[278] = 0.0;
   out_6354661358434590624[279] = 0.0;
   out_6354661358434590624[280] = 0.0;
   out_6354661358434590624[281] = 0.0;
   out_6354661358434590624[282] = 0.0;
   out_6354661358434590624[283] = 0.0;
   out_6354661358434590624[284] = 0.0;
   out_6354661358434590624[285] = 1.0;
   out_6354661358434590624[286] = 0.0;
   out_6354661358434590624[287] = 0.0;
   out_6354661358434590624[288] = 0.0;
   out_6354661358434590624[289] = 0.0;
   out_6354661358434590624[290] = 0.0;
   out_6354661358434590624[291] = 0.0;
   out_6354661358434590624[292] = 0.0;
   out_6354661358434590624[293] = 0.0;
   out_6354661358434590624[294] = 0.0;
   out_6354661358434590624[295] = 0.0;
   out_6354661358434590624[296] = 0.0;
   out_6354661358434590624[297] = 0.0;
   out_6354661358434590624[298] = 0.0;
   out_6354661358434590624[299] = 0.0;
   out_6354661358434590624[300] = 0.0;
   out_6354661358434590624[301] = 0.0;
   out_6354661358434590624[302] = 0.0;
   out_6354661358434590624[303] = 0.0;
   out_6354661358434590624[304] = 1.0;
   out_6354661358434590624[305] = 0.0;
   out_6354661358434590624[306] = 0.0;
   out_6354661358434590624[307] = 0.0;
   out_6354661358434590624[308] = 0.0;
   out_6354661358434590624[309] = 0.0;
   out_6354661358434590624[310] = 0.0;
   out_6354661358434590624[311] = 0.0;
   out_6354661358434590624[312] = 0.0;
   out_6354661358434590624[313] = 0.0;
   out_6354661358434590624[314] = 0.0;
   out_6354661358434590624[315] = 0.0;
   out_6354661358434590624[316] = 0.0;
   out_6354661358434590624[317] = 0.0;
   out_6354661358434590624[318] = 0.0;
   out_6354661358434590624[319] = 0.0;
   out_6354661358434590624[320] = 0.0;
   out_6354661358434590624[321] = 0.0;
   out_6354661358434590624[322] = 0.0;
   out_6354661358434590624[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8095278054187689310) {
   out_8095278054187689310[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8095278054187689310[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8095278054187689310[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8095278054187689310[3] = dt*state[12] + state[3];
   out_8095278054187689310[4] = dt*state[13] + state[4];
   out_8095278054187689310[5] = dt*state[14] + state[5];
   out_8095278054187689310[6] = state[6];
   out_8095278054187689310[7] = state[7];
   out_8095278054187689310[8] = state[8];
   out_8095278054187689310[9] = state[9];
   out_8095278054187689310[10] = state[10];
   out_8095278054187689310[11] = state[11];
   out_8095278054187689310[12] = state[12];
   out_8095278054187689310[13] = state[13];
   out_8095278054187689310[14] = state[14];
   out_8095278054187689310[15] = state[15];
   out_8095278054187689310[16] = state[16];
   out_8095278054187689310[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3770709316649208158) {
   out_3770709316649208158[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3770709316649208158[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3770709316649208158[2] = 0;
   out_3770709316649208158[3] = 0;
   out_3770709316649208158[4] = 0;
   out_3770709316649208158[5] = 0;
   out_3770709316649208158[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3770709316649208158[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3770709316649208158[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3770709316649208158[9] = 0;
   out_3770709316649208158[10] = 0;
   out_3770709316649208158[11] = 0;
   out_3770709316649208158[12] = 0;
   out_3770709316649208158[13] = 0;
   out_3770709316649208158[14] = 0;
   out_3770709316649208158[15] = 0;
   out_3770709316649208158[16] = 0;
   out_3770709316649208158[17] = 0;
   out_3770709316649208158[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3770709316649208158[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3770709316649208158[20] = 0;
   out_3770709316649208158[21] = 0;
   out_3770709316649208158[22] = 0;
   out_3770709316649208158[23] = 0;
   out_3770709316649208158[24] = 0;
   out_3770709316649208158[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3770709316649208158[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3770709316649208158[27] = 0;
   out_3770709316649208158[28] = 0;
   out_3770709316649208158[29] = 0;
   out_3770709316649208158[30] = 0;
   out_3770709316649208158[31] = 0;
   out_3770709316649208158[32] = 0;
   out_3770709316649208158[33] = 0;
   out_3770709316649208158[34] = 0;
   out_3770709316649208158[35] = 0;
   out_3770709316649208158[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3770709316649208158[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3770709316649208158[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3770709316649208158[39] = 0;
   out_3770709316649208158[40] = 0;
   out_3770709316649208158[41] = 0;
   out_3770709316649208158[42] = 0;
   out_3770709316649208158[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3770709316649208158[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3770709316649208158[45] = 0;
   out_3770709316649208158[46] = 0;
   out_3770709316649208158[47] = 0;
   out_3770709316649208158[48] = 0;
   out_3770709316649208158[49] = 0;
   out_3770709316649208158[50] = 0;
   out_3770709316649208158[51] = 0;
   out_3770709316649208158[52] = 0;
   out_3770709316649208158[53] = 0;
   out_3770709316649208158[54] = 0;
   out_3770709316649208158[55] = 0;
   out_3770709316649208158[56] = 0;
   out_3770709316649208158[57] = 1;
   out_3770709316649208158[58] = 0;
   out_3770709316649208158[59] = 0;
   out_3770709316649208158[60] = 0;
   out_3770709316649208158[61] = 0;
   out_3770709316649208158[62] = 0;
   out_3770709316649208158[63] = 0;
   out_3770709316649208158[64] = 0;
   out_3770709316649208158[65] = 0;
   out_3770709316649208158[66] = dt;
   out_3770709316649208158[67] = 0;
   out_3770709316649208158[68] = 0;
   out_3770709316649208158[69] = 0;
   out_3770709316649208158[70] = 0;
   out_3770709316649208158[71] = 0;
   out_3770709316649208158[72] = 0;
   out_3770709316649208158[73] = 0;
   out_3770709316649208158[74] = 0;
   out_3770709316649208158[75] = 0;
   out_3770709316649208158[76] = 1;
   out_3770709316649208158[77] = 0;
   out_3770709316649208158[78] = 0;
   out_3770709316649208158[79] = 0;
   out_3770709316649208158[80] = 0;
   out_3770709316649208158[81] = 0;
   out_3770709316649208158[82] = 0;
   out_3770709316649208158[83] = 0;
   out_3770709316649208158[84] = 0;
   out_3770709316649208158[85] = dt;
   out_3770709316649208158[86] = 0;
   out_3770709316649208158[87] = 0;
   out_3770709316649208158[88] = 0;
   out_3770709316649208158[89] = 0;
   out_3770709316649208158[90] = 0;
   out_3770709316649208158[91] = 0;
   out_3770709316649208158[92] = 0;
   out_3770709316649208158[93] = 0;
   out_3770709316649208158[94] = 0;
   out_3770709316649208158[95] = 1;
   out_3770709316649208158[96] = 0;
   out_3770709316649208158[97] = 0;
   out_3770709316649208158[98] = 0;
   out_3770709316649208158[99] = 0;
   out_3770709316649208158[100] = 0;
   out_3770709316649208158[101] = 0;
   out_3770709316649208158[102] = 0;
   out_3770709316649208158[103] = 0;
   out_3770709316649208158[104] = dt;
   out_3770709316649208158[105] = 0;
   out_3770709316649208158[106] = 0;
   out_3770709316649208158[107] = 0;
   out_3770709316649208158[108] = 0;
   out_3770709316649208158[109] = 0;
   out_3770709316649208158[110] = 0;
   out_3770709316649208158[111] = 0;
   out_3770709316649208158[112] = 0;
   out_3770709316649208158[113] = 0;
   out_3770709316649208158[114] = 1;
   out_3770709316649208158[115] = 0;
   out_3770709316649208158[116] = 0;
   out_3770709316649208158[117] = 0;
   out_3770709316649208158[118] = 0;
   out_3770709316649208158[119] = 0;
   out_3770709316649208158[120] = 0;
   out_3770709316649208158[121] = 0;
   out_3770709316649208158[122] = 0;
   out_3770709316649208158[123] = 0;
   out_3770709316649208158[124] = 0;
   out_3770709316649208158[125] = 0;
   out_3770709316649208158[126] = 0;
   out_3770709316649208158[127] = 0;
   out_3770709316649208158[128] = 0;
   out_3770709316649208158[129] = 0;
   out_3770709316649208158[130] = 0;
   out_3770709316649208158[131] = 0;
   out_3770709316649208158[132] = 0;
   out_3770709316649208158[133] = 1;
   out_3770709316649208158[134] = 0;
   out_3770709316649208158[135] = 0;
   out_3770709316649208158[136] = 0;
   out_3770709316649208158[137] = 0;
   out_3770709316649208158[138] = 0;
   out_3770709316649208158[139] = 0;
   out_3770709316649208158[140] = 0;
   out_3770709316649208158[141] = 0;
   out_3770709316649208158[142] = 0;
   out_3770709316649208158[143] = 0;
   out_3770709316649208158[144] = 0;
   out_3770709316649208158[145] = 0;
   out_3770709316649208158[146] = 0;
   out_3770709316649208158[147] = 0;
   out_3770709316649208158[148] = 0;
   out_3770709316649208158[149] = 0;
   out_3770709316649208158[150] = 0;
   out_3770709316649208158[151] = 0;
   out_3770709316649208158[152] = 1;
   out_3770709316649208158[153] = 0;
   out_3770709316649208158[154] = 0;
   out_3770709316649208158[155] = 0;
   out_3770709316649208158[156] = 0;
   out_3770709316649208158[157] = 0;
   out_3770709316649208158[158] = 0;
   out_3770709316649208158[159] = 0;
   out_3770709316649208158[160] = 0;
   out_3770709316649208158[161] = 0;
   out_3770709316649208158[162] = 0;
   out_3770709316649208158[163] = 0;
   out_3770709316649208158[164] = 0;
   out_3770709316649208158[165] = 0;
   out_3770709316649208158[166] = 0;
   out_3770709316649208158[167] = 0;
   out_3770709316649208158[168] = 0;
   out_3770709316649208158[169] = 0;
   out_3770709316649208158[170] = 0;
   out_3770709316649208158[171] = 1;
   out_3770709316649208158[172] = 0;
   out_3770709316649208158[173] = 0;
   out_3770709316649208158[174] = 0;
   out_3770709316649208158[175] = 0;
   out_3770709316649208158[176] = 0;
   out_3770709316649208158[177] = 0;
   out_3770709316649208158[178] = 0;
   out_3770709316649208158[179] = 0;
   out_3770709316649208158[180] = 0;
   out_3770709316649208158[181] = 0;
   out_3770709316649208158[182] = 0;
   out_3770709316649208158[183] = 0;
   out_3770709316649208158[184] = 0;
   out_3770709316649208158[185] = 0;
   out_3770709316649208158[186] = 0;
   out_3770709316649208158[187] = 0;
   out_3770709316649208158[188] = 0;
   out_3770709316649208158[189] = 0;
   out_3770709316649208158[190] = 1;
   out_3770709316649208158[191] = 0;
   out_3770709316649208158[192] = 0;
   out_3770709316649208158[193] = 0;
   out_3770709316649208158[194] = 0;
   out_3770709316649208158[195] = 0;
   out_3770709316649208158[196] = 0;
   out_3770709316649208158[197] = 0;
   out_3770709316649208158[198] = 0;
   out_3770709316649208158[199] = 0;
   out_3770709316649208158[200] = 0;
   out_3770709316649208158[201] = 0;
   out_3770709316649208158[202] = 0;
   out_3770709316649208158[203] = 0;
   out_3770709316649208158[204] = 0;
   out_3770709316649208158[205] = 0;
   out_3770709316649208158[206] = 0;
   out_3770709316649208158[207] = 0;
   out_3770709316649208158[208] = 0;
   out_3770709316649208158[209] = 1;
   out_3770709316649208158[210] = 0;
   out_3770709316649208158[211] = 0;
   out_3770709316649208158[212] = 0;
   out_3770709316649208158[213] = 0;
   out_3770709316649208158[214] = 0;
   out_3770709316649208158[215] = 0;
   out_3770709316649208158[216] = 0;
   out_3770709316649208158[217] = 0;
   out_3770709316649208158[218] = 0;
   out_3770709316649208158[219] = 0;
   out_3770709316649208158[220] = 0;
   out_3770709316649208158[221] = 0;
   out_3770709316649208158[222] = 0;
   out_3770709316649208158[223] = 0;
   out_3770709316649208158[224] = 0;
   out_3770709316649208158[225] = 0;
   out_3770709316649208158[226] = 0;
   out_3770709316649208158[227] = 0;
   out_3770709316649208158[228] = 1;
   out_3770709316649208158[229] = 0;
   out_3770709316649208158[230] = 0;
   out_3770709316649208158[231] = 0;
   out_3770709316649208158[232] = 0;
   out_3770709316649208158[233] = 0;
   out_3770709316649208158[234] = 0;
   out_3770709316649208158[235] = 0;
   out_3770709316649208158[236] = 0;
   out_3770709316649208158[237] = 0;
   out_3770709316649208158[238] = 0;
   out_3770709316649208158[239] = 0;
   out_3770709316649208158[240] = 0;
   out_3770709316649208158[241] = 0;
   out_3770709316649208158[242] = 0;
   out_3770709316649208158[243] = 0;
   out_3770709316649208158[244] = 0;
   out_3770709316649208158[245] = 0;
   out_3770709316649208158[246] = 0;
   out_3770709316649208158[247] = 1;
   out_3770709316649208158[248] = 0;
   out_3770709316649208158[249] = 0;
   out_3770709316649208158[250] = 0;
   out_3770709316649208158[251] = 0;
   out_3770709316649208158[252] = 0;
   out_3770709316649208158[253] = 0;
   out_3770709316649208158[254] = 0;
   out_3770709316649208158[255] = 0;
   out_3770709316649208158[256] = 0;
   out_3770709316649208158[257] = 0;
   out_3770709316649208158[258] = 0;
   out_3770709316649208158[259] = 0;
   out_3770709316649208158[260] = 0;
   out_3770709316649208158[261] = 0;
   out_3770709316649208158[262] = 0;
   out_3770709316649208158[263] = 0;
   out_3770709316649208158[264] = 0;
   out_3770709316649208158[265] = 0;
   out_3770709316649208158[266] = 1;
   out_3770709316649208158[267] = 0;
   out_3770709316649208158[268] = 0;
   out_3770709316649208158[269] = 0;
   out_3770709316649208158[270] = 0;
   out_3770709316649208158[271] = 0;
   out_3770709316649208158[272] = 0;
   out_3770709316649208158[273] = 0;
   out_3770709316649208158[274] = 0;
   out_3770709316649208158[275] = 0;
   out_3770709316649208158[276] = 0;
   out_3770709316649208158[277] = 0;
   out_3770709316649208158[278] = 0;
   out_3770709316649208158[279] = 0;
   out_3770709316649208158[280] = 0;
   out_3770709316649208158[281] = 0;
   out_3770709316649208158[282] = 0;
   out_3770709316649208158[283] = 0;
   out_3770709316649208158[284] = 0;
   out_3770709316649208158[285] = 1;
   out_3770709316649208158[286] = 0;
   out_3770709316649208158[287] = 0;
   out_3770709316649208158[288] = 0;
   out_3770709316649208158[289] = 0;
   out_3770709316649208158[290] = 0;
   out_3770709316649208158[291] = 0;
   out_3770709316649208158[292] = 0;
   out_3770709316649208158[293] = 0;
   out_3770709316649208158[294] = 0;
   out_3770709316649208158[295] = 0;
   out_3770709316649208158[296] = 0;
   out_3770709316649208158[297] = 0;
   out_3770709316649208158[298] = 0;
   out_3770709316649208158[299] = 0;
   out_3770709316649208158[300] = 0;
   out_3770709316649208158[301] = 0;
   out_3770709316649208158[302] = 0;
   out_3770709316649208158[303] = 0;
   out_3770709316649208158[304] = 1;
   out_3770709316649208158[305] = 0;
   out_3770709316649208158[306] = 0;
   out_3770709316649208158[307] = 0;
   out_3770709316649208158[308] = 0;
   out_3770709316649208158[309] = 0;
   out_3770709316649208158[310] = 0;
   out_3770709316649208158[311] = 0;
   out_3770709316649208158[312] = 0;
   out_3770709316649208158[313] = 0;
   out_3770709316649208158[314] = 0;
   out_3770709316649208158[315] = 0;
   out_3770709316649208158[316] = 0;
   out_3770709316649208158[317] = 0;
   out_3770709316649208158[318] = 0;
   out_3770709316649208158[319] = 0;
   out_3770709316649208158[320] = 0;
   out_3770709316649208158[321] = 0;
   out_3770709316649208158[322] = 0;
   out_3770709316649208158[323] = 1;
}
void h_4(double *state, double *unused, double *out_5216344692729100137) {
   out_5216344692729100137[0] = state[6] + state[9];
   out_5216344692729100137[1] = state[7] + state[10];
   out_5216344692729100137[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5299148808097034899) {
   out_5299148808097034899[0] = 0;
   out_5299148808097034899[1] = 0;
   out_5299148808097034899[2] = 0;
   out_5299148808097034899[3] = 0;
   out_5299148808097034899[4] = 0;
   out_5299148808097034899[5] = 0;
   out_5299148808097034899[6] = 1;
   out_5299148808097034899[7] = 0;
   out_5299148808097034899[8] = 0;
   out_5299148808097034899[9] = 1;
   out_5299148808097034899[10] = 0;
   out_5299148808097034899[11] = 0;
   out_5299148808097034899[12] = 0;
   out_5299148808097034899[13] = 0;
   out_5299148808097034899[14] = 0;
   out_5299148808097034899[15] = 0;
   out_5299148808097034899[16] = 0;
   out_5299148808097034899[17] = 0;
   out_5299148808097034899[18] = 0;
   out_5299148808097034899[19] = 0;
   out_5299148808097034899[20] = 0;
   out_5299148808097034899[21] = 0;
   out_5299148808097034899[22] = 0;
   out_5299148808097034899[23] = 0;
   out_5299148808097034899[24] = 0;
   out_5299148808097034899[25] = 1;
   out_5299148808097034899[26] = 0;
   out_5299148808097034899[27] = 0;
   out_5299148808097034899[28] = 1;
   out_5299148808097034899[29] = 0;
   out_5299148808097034899[30] = 0;
   out_5299148808097034899[31] = 0;
   out_5299148808097034899[32] = 0;
   out_5299148808097034899[33] = 0;
   out_5299148808097034899[34] = 0;
   out_5299148808097034899[35] = 0;
   out_5299148808097034899[36] = 0;
   out_5299148808097034899[37] = 0;
   out_5299148808097034899[38] = 0;
   out_5299148808097034899[39] = 0;
   out_5299148808097034899[40] = 0;
   out_5299148808097034899[41] = 0;
   out_5299148808097034899[42] = 0;
   out_5299148808097034899[43] = 0;
   out_5299148808097034899[44] = 1;
   out_5299148808097034899[45] = 0;
   out_5299148808097034899[46] = 0;
   out_5299148808097034899[47] = 1;
   out_5299148808097034899[48] = 0;
   out_5299148808097034899[49] = 0;
   out_5299148808097034899[50] = 0;
   out_5299148808097034899[51] = 0;
   out_5299148808097034899[52] = 0;
   out_5299148808097034899[53] = 0;
}
void h_10(double *state, double *unused, double *out_554562371917198124) {
   out_554562371917198124[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_554562371917198124[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_554562371917198124[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1593987445396403291) {
   out_1593987445396403291[0] = 0;
   out_1593987445396403291[1] = 9.8100000000000005*cos(state[1]);
   out_1593987445396403291[2] = 0;
   out_1593987445396403291[3] = 0;
   out_1593987445396403291[4] = -state[8];
   out_1593987445396403291[5] = state[7];
   out_1593987445396403291[6] = 0;
   out_1593987445396403291[7] = state[5];
   out_1593987445396403291[8] = -state[4];
   out_1593987445396403291[9] = 0;
   out_1593987445396403291[10] = 0;
   out_1593987445396403291[11] = 0;
   out_1593987445396403291[12] = 1;
   out_1593987445396403291[13] = 0;
   out_1593987445396403291[14] = 0;
   out_1593987445396403291[15] = 1;
   out_1593987445396403291[16] = 0;
   out_1593987445396403291[17] = 0;
   out_1593987445396403291[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1593987445396403291[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1593987445396403291[20] = 0;
   out_1593987445396403291[21] = state[8];
   out_1593987445396403291[22] = 0;
   out_1593987445396403291[23] = -state[6];
   out_1593987445396403291[24] = -state[5];
   out_1593987445396403291[25] = 0;
   out_1593987445396403291[26] = state[3];
   out_1593987445396403291[27] = 0;
   out_1593987445396403291[28] = 0;
   out_1593987445396403291[29] = 0;
   out_1593987445396403291[30] = 0;
   out_1593987445396403291[31] = 1;
   out_1593987445396403291[32] = 0;
   out_1593987445396403291[33] = 0;
   out_1593987445396403291[34] = 1;
   out_1593987445396403291[35] = 0;
   out_1593987445396403291[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1593987445396403291[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1593987445396403291[38] = 0;
   out_1593987445396403291[39] = -state[7];
   out_1593987445396403291[40] = state[6];
   out_1593987445396403291[41] = 0;
   out_1593987445396403291[42] = state[4];
   out_1593987445396403291[43] = -state[3];
   out_1593987445396403291[44] = 0;
   out_1593987445396403291[45] = 0;
   out_1593987445396403291[46] = 0;
   out_1593987445396403291[47] = 0;
   out_1593987445396403291[48] = 0;
   out_1593987445396403291[49] = 0;
   out_1593987445396403291[50] = 1;
   out_1593987445396403291[51] = 0;
   out_1593987445396403291[52] = 0;
   out_1593987445396403291[53] = 1;
}
void h_13(double *state, double *unused, double *out_4950902120424560282) {
   out_4950902120424560282[0] = state[3];
   out_4950902120424560282[1] = state[4];
   out_4950902120424560282[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1465393344794510875) {
   out_1465393344794510875[0] = 0;
   out_1465393344794510875[1] = 0;
   out_1465393344794510875[2] = 0;
   out_1465393344794510875[3] = 1;
   out_1465393344794510875[4] = 0;
   out_1465393344794510875[5] = 0;
   out_1465393344794510875[6] = 0;
   out_1465393344794510875[7] = 0;
   out_1465393344794510875[8] = 0;
   out_1465393344794510875[9] = 0;
   out_1465393344794510875[10] = 0;
   out_1465393344794510875[11] = 0;
   out_1465393344794510875[12] = 0;
   out_1465393344794510875[13] = 0;
   out_1465393344794510875[14] = 0;
   out_1465393344794510875[15] = 0;
   out_1465393344794510875[16] = 0;
   out_1465393344794510875[17] = 0;
   out_1465393344794510875[18] = 0;
   out_1465393344794510875[19] = 0;
   out_1465393344794510875[20] = 0;
   out_1465393344794510875[21] = 0;
   out_1465393344794510875[22] = 1;
   out_1465393344794510875[23] = 0;
   out_1465393344794510875[24] = 0;
   out_1465393344794510875[25] = 0;
   out_1465393344794510875[26] = 0;
   out_1465393344794510875[27] = 0;
   out_1465393344794510875[28] = 0;
   out_1465393344794510875[29] = 0;
   out_1465393344794510875[30] = 0;
   out_1465393344794510875[31] = 0;
   out_1465393344794510875[32] = 0;
   out_1465393344794510875[33] = 0;
   out_1465393344794510875[34] = 0;
   out_1465393344794510875[35] = 0;
   out_1465393344794510875[36] = 0;
   out_1465393344794510875[37] = 0;
   out_1465393344794510875[38] = 0;
   out_1465393344794510875[39] = 0;
   out_1465393344794510875[40] = 0;
   out_1465393344794510875[41] = 1;
   out_1465393344794510875[42] = 0;
   out_1465393344794510875[43] = 0;
   out_1465393344794510875[44] = 0;
   out_1465393344794510875[45] = 0;
   out_1465393344794510875[46] = 0;
   out_1465393344794510875[47] = 0;
   out_1465393344794510875[48] = 0;
   out_1465393344794510875[49] = 0;
   out_1465393344794510875[50] = 0;
   out_1465393344794510875[51] = 0;
   out_1465393344794510875[52] = 0;
   out_1465393344794510875[53] = 0;
}
void h_14(double *state, double *unused, double *out_3014631028434448447) {
   out_3014631028434448447[0] = state[6];
   out_3014631028434448447[1] = state[7];
   out_3014631028434448447[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2216360375801662603) {
   out_2216360375801662603[0] = 0;
   out_2216360375801662603[1] = 0;
   out_2216360375801662603[2] = 0;
   out_2216360375801662603[3] = 0;
   out_2216360375801662603[4] = 0;
   out_2216360375801662603[5] = 0;
   out_2216360375801662603[6] = 1;
   out_2216360375801662603[7] = 0;
   out_2216360375801662603[8] = 0;
   out_2216360375801662603[9] = 0;
   out_2216360375801662603[10] = 0;
   out_2216360375801662603[11] = 0;
   out_2216360375801662603[12] = 0;
   out_2216360375801662603[13] = 0;
   out_2216360375801662603[14] = 0;
   out_2216360375801662603[15] = 0;
   out_2216360375801662603[16] = 0;
   out_2216360375801662603[17] = 0;
   out_2216360375801662603[18] = 0;
   out_2216360375801662603[19] = 0;
   out_2216360375801662603[20] = 0;
   out_2216360375801662603[21] = 0;
   out_2216360375801662603[22] = 0;
   out_2216360375801662603[23] = 0;
   out_2216360375801662603[24] = 0;
   out_2216360375801662603[25] = 1;
   out_2216360375801662603[26] = 0;
   out_2216360375801662603[27] = 0;
   out_2216360375801662603[28] = 0;
   out_2216360375801662603[29] = 0;
   out_2216360375801662603[30] = 0;
   out_2216360375801662603[31] = 0;
   out_2216360375801662603[32] = 0;
   out_2216360375801662603[33] = 0;
   out_2216360375801662603[34] = 0;
   out_2216360375801662603[35] = 0;
   out_2216360375801662603[36] = 0;
   out_2216360375801662603[37] = 0;
   out_2216360375801662603[38] = 0;
   out_2216360375801662603[39] = 0;
   out_2216360375801662603[40] = 0;
   out_2216360375801662603[41] = 0;
   out_2216360375801662603[42] = 0;
   out_2216360375801662603[43] = 0;
   out_2216360375801662603[44] = 1;
   out_2216360375801662603[45] = 0;
   out_2216360375801662603[46] = 0;
   out_2216360375801662603[47] = 0;
   out_2216360375801662603[48] = 0;
   out_2216360375801662603[49] = 0;
   out_2216360375801662603[50] = 0;
   out_2216360375801662603[51] = 0;
   out_2216360375801662603[52] = 0;
   out_2216360375801662603[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_1580935810834624199) {
  err_fun(nom_x, delta_x, out_1580935810834624199);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9071987282294679164) {
  inv_err_fun(nom_x, true_x, out_9071987282294679164);
}
void pose_H_mod_fun(double *state, double *out_6354661358434590624) {
  H_mod_fun(state, out_6354661358434590624);
}
void pose_f_fun(double *state, double dt, double *out_8095278054187689310) {
  f_fun(state,  dt, out_8095278054187689310);
}
void pose_F_fun(double *state, double dt, double *out_3770709316649208158) {
  F_fun(state,  dt, out_3770709316649208158);
}
void pose_h_4(double *state, double *unused, double *out_5216344692729100137) {
  h_4(state, unused, out_5216344692729100137);
}
void pose_H_4(double *state, double *unused, double *out_5299148808097034899) {
  H_4(state, unused, out_5299148808097034899);
}
void pose_h_10(double *state, double *unused, double *out_554562371917198124) {
  h_10(state, unused, out_554562371917198124);
}
void pose_H_10(double *state, double *unused, double *out_1593987445396403291) {
  H_10(state, unused, out_1593987445396403291);
}
void pose_h_13(double *state, double *unused, double *out_4950902120424560282) {
  h_13(state, unused, out_4950902120424560282);
}
void pose_H_13(double *state, double *unused, double *out_1465393344794510875) {
  H_13(state, unused, out_1465393344794510875);
}
void pose_h_14(double *state, double *unused, double *out_3014631028434448447) {
  h_14(state, unused, out_3014631028434448447);
}
void pose_H_14(double *state, double *unused, double *out_2216360375801662603) {
  H_14(state, unused, out_2216360375801662603);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
