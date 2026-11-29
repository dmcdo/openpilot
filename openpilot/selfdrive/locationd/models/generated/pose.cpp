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
void err_fun(double *nom_x, double *delta_x, double *out_4945930081934695870) {
   out_4945930081934695870[0] = delta_x[0] + nom_x[0];
   out_4945930081934695870[1] = delta_x[1] + nom_x[1];
   out_4945930081934695870[2] = delta_x[2] + nom_x[2];
   out_4945930081934695870[3] = delta_x[3] + nom_x[3];
   out_4945930081934695870[4] = delta_x[4] + nom_x[4];
   out_4945930081934695870[5] = delta_x[5] + nom_x[5];
   out_4945930081934695870[6] = delta_x[6] + nom_x[6];
   out_4945930081934695870[7] = delta_x[7] + nom_x[7];
   out_4945930081934695870[8] = delta_x[8] + nom_x[8];
   out_4945930081934695870[9] = delta_x[9] + nom_x[9];
   out_4945930081934695870[10] = delta_x[10] + nom_x[10];
   out_4945930081934695870[11] = delta_x[11] + nom_x[11];
   out_4945930081934695870[12] = delta_x[12] + nom_x[12];
   out_4945930081934695870[13] = delta_x[13] + nom_x[13];
   out_4945930081934695870[14] = delta_x[14] + nom_x[14];
   out_4945930081934695870[15] = delta_x[15] + nom_x[15];
   out_4945930081934695870[16] = delta_x[16] + nom_x[16];
   out_4945930081934695870[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2374596305757551912) {
   out_2374596305757551912[0] = -nom_x[0] + true_x[0];
   out_2374596305757551912[1] = -nom_x[1] + true_x[1];
   out_2374596305757551912[2] = -nom_x[2] + true_x[2];
   out_2374596305757551912[3] = -nom_x[3] + true_x[3];
   out_2374596305757551912[4] = -nom_x[4] + true_x[4];
   out_2374596305757551912[5] = -nom_x[5] + true_x[5];
   out_2374596305757551912[6] = -nom_x[6] + true_x[6];
   out_2374596305757551912[7] = -nom_x[7] + true_x[7];
   out_2374596305757551912[8] = -nom_x[8] + true_x[8];
   out_2374596305757551912[9] = -nom_x[9] + true_x[9];
   out_2374596305757551912[10] = -nom_x[10] + true_x[10];
   out_2374596305757551912[11] = -nom_x[11] + true_x[11];
   out_2374596305757551912[12] = -nom_x[12] + true_x[12];
   out_2374596305757551912[13] = -nom_x[13] + true_x[13];
   out_2374596305757551912[14] = -nom_x[14] + true_x[14];
   out_2374596305757551912[15] = -nom_x[15] + true_x[15];
   out_2374596305757551912[16] = -nom_x[16] + true_x[16];
   out_2374596305757551912[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3153056659412666736) {
   out_3153056659412666736[0] = 1.0;
   out_3153056659412666736[1] = 0.0;
   out_3153056659412666736[2] = 0.0;
   out_3153056659412666736[3] = 0.0;
   out_3153056659412666736[4] = 0.0;
   out_3153056659412666736[5] = 0.0;
   out_3153056659412666736[6] = 0.0;
   out_3153056659412666736[7] = 0.0;
   out_3153056659412666736[8] = 0.0;
   out_3153056659412666736[9] = 0.0;
   out_3153056659412666736[10] = 0.0;
   out_3153056659412666736[11] = 0.0;
   out_3153056659412666736[12] = 0.0;
   out_3153056659412666736[13] = 0.0;
   out_3153056659412666736[14] = 0.0;
   out_3153056659412666736[15] = 0.0;
   out_3153056659412666736[16] = 0.0;
   out_3153056659412666736[17] = 0.0;
   out_3153056659412666736[18] = 0.0;
   out_3153056659412666736[19] = 1.0;
   out_3153056659412666736[20] = 0.0;
   out_3153056659412666736[21] = 0.0;
   out_3153056659412666736[22] = 0.0;
   out_3153056659412666736[23] = 0.0;
   out_3153056659412666736[24] = 0.0;
   out_3153056659412666736[25] = 0.0;
   out_3153056659412666736[26] = 0.0;
   out_3153056659412666736[27] = 0.0;
   out_3153056659412666736[28] = 0.0;
   out_3153056659412666736[29] = 0.0;
   out_3153056659412666736[30] = 0.0;
   out_3153056659412666736[31] = 0.0;
   out_3153056659412666736[32] = 0.0;
   out_3153056659412666736[33] = 0.0;
   out_3153056659412666736[34] = 0.0;
   out_3153056659412666736[35] = 0.0;
   out_3153056659412666736[36] = 0.0;
   out_3153056659412666736[37] = 0.0;
   out_3153056659412666736[38] = 1.0;
   out_3153056659412666736[39] = 0.0;
   out_3153056659412666736[40] = 0.0;
   out_3153056659412666736[41] = 0.0;
   out_3153056659412666736[42] = 0.0;
   out_3153056659412666736[43] = 0.0;
   out_3153056659412666736[44] = 0.0;
   out_3153056659412666736[45] = 0.0;
   out_3153056659412666736[46] = 0.0;
   out_3153056659412666736[47] = 0.0;
   out_3153056659412666736[48] = 0.0;
   out_3153056659412666736[49] = 0.0;
   out_3153056659412666736[50] = 0.0;
   out_3153056659412666736[51] = 0.0;
   out_3153056659412666736[52] = 0.0;
   out_3153056659412666736[53] = 0.0;
   out_3153056659412666736[54] = 0.0;
   out_3153056659412666736[55] = 0.0;
   out_3153056659412666736[56] = 0.0;
   out_3153056659412666736[57] = 1.0;
   out_3153056659412666736[58] = 0.0;
   out_3153056659412666736[59] = 0.0;
   out_3153056659412666736[60] = 0.0;
   out_3153056659412666736[61] = 0.0;
   out_3153056659412666736[62] = 0.0;
   out_3153056659412666736[63] = 0.0;
   out_3153056659412666736[64] = 0.0;
   out_3153056659412666736[65] = 0.0;
   out_3153056659412666736[66] = 0.0;
   out_3153056659412666736[67] = 0.0;
   out_3153056659412666736[68] = 0.0;
   out_3153056659412666736[69] = 0.0;
   out_3153056659412666736[70] = 0.0;
   out_3153056659412666736[71] = 0.0;
   out_3153056659412666736[72] = 0.0;
   out_3153056659412666736[73] = 0.0;
   out_3153056659412666736[74] = 0.0;
   out_3153056659412666736[75] = 0.0;
   out_3153056659412666736[76] = 1.0;
   out_3153056659412666736[77] = 0.0;
   out_3153056659412666736[78] = 0.0;
   out_3153056659412666736[79] = 0.0;
   out_3153056659412666736[80] = 0.0;
   out_3153056659412666736[81] = 0.0;
   out_3153056659412666736[82] = 0.0;
   out_3153056659412666736[83] = 0.0;
   out_3153056659412666736[84] = 0.0;
   out_3153056659412666736[85] = 0.0;
   out_3153056659412666736[86] = 0.0;
   out_3153056659412666736[87] = 0.0;
   out_3153056659412666736[88] = 0.0;
   out_3153056659412666736[89] = 0.0;
   out_3153056659412666736[90] = 0.0;
   out_3153056659412666736[91] = 0.0;
   out_3153056659412666736[92] = 0.0;
   out_3153056659412666736[93] = 0.0;
   out_3153056659412666736[94] = 0.0;
   out_3153056659412666736[95] = 1.0;
   out_3153056659412666736[96] = 0.0;
   out_3153056659412666736[97] = 0.0;
   out_3153056659412666736[98] = 0.0;
   out_3153056659412666736[99] = 0.0;
   out_3153056659412666736[100] = 0.0;
   out_3153056659412666736[101] = 0.0;
   out_3153056659412666736[102] = 0.0;
   out_3153056659412666736[103] = 0.0;
   out_3153056659412666736[104] = 0.0;
   out_3153056659412666736[105] = 0.0;
   out_3153056659412666736[106] = 0.0;
   out_3153056659412666736[107] = 0.0;
   out_3153056659412666736[108] = 0.0;
   out_3153056659412666736[109] = 0.0;
   out_3153056659412666736[110] = 0.0;
   out_3153056659412666736[111] = 0.0;
   out_3153056659412666736[112] = 0.0;
   out_3153056659412666736[113] = 0.0;
   out_3153056659412666736[114] = 1.0;
   out_3153056659412666736[115] = 0.0;
   out_3153056659412666736[116] = 0.0;
   out_3153056659412666736[117] = 0.0;
   out_3153056659412666736[118] = 0.0;
   out_3153056659412666736[119] = 0.0;
   out_3153056659412666736[120] = 0.0;
   out_3153056659412666736[121] = 0.0;
   out_3153056659412666736[122] = 0.0;
   out_3153056659412666736[123] = 0.0;
   out_3153056659412666736[124] = 0.0;
   out_3153056659412666736[125] = 0.0;
   out_3153056659412666736[126] = 0.0;
   out_3153056659412666736[127] = 0.0;
   out_3153056659412666736[128] = 0.0;
   out_3153056659412666736[129] = 0.0;
   out_3153056659412666736[130] = 0.0;
   out_3153056659412666736[131] = 0.0;
   out_3153056659412666736[132] = 0.0;
   out_3153056659412666736[133] = 1.0;
   out_3153056659412666736[134] = 0.0;
   out_3153056659412666736[135] = 0.0;
   out_3153056659412666736[136] = 0.0;
   out_3153056659412666736[137] = 0.0;
   out_3153056659412666736[138] = 0.0;
   out_3153056659412666736[139] = 0.0;
   out_3153056659412666736[140] = 0.0;
   out_3153056659412666736[141] = 0.0;
   out_3153056659412666736[142] = 0.0;
   out_3153056659412666736[143] = 0.0;
   out_3153056659412666736[144] = 0.0;
   out_3153056659412666736[145] = 0.0;
   out_3153056659412666736[146] = 0.0;
   out_3153056659412666736[147] = 0.0;
   out_3153056659412666736[148] = 0.0;
   out_3153056659412666736[149] = 0.0;
   out_3153056659412666736[150] = 0.0;
   out_3153056659412666736[151] = 0.0;
   out_3153056659412666736[152] = 1.0;
   out_3153056659412666736[153] = 0.0;
   out_3153056659412666736[154] = 0.0;
   out_3153056659412666736[155] = 0.0;
   out_3153056659412666736[156] = 0.0;
   out_3153056659412666736[157] = 0.0;
   out_3153056659412666736[158] = 0.0;
   out_3153056659412666736[159] = 0.0;
   out_3153056659412666736[160] = 0.0;
   out_3153056659412666736[161] = 0.0;
   out_3153056659412666736[162] = 0.0;
   out_3153056659412666736[163] = 0.0;
   out_3153056659412666736[164] = 0.0;
   out_3153056659412666736[165] = 0.0;
   out_3153056659412666736[166] = 0.0;
   out_3153056659412666736[167] = 0.0;
   out_3153056659412666736[168] = 0.0;
   out_3153056659412666736[169] = 0.0;
   out_3153056659412666736[170] = 0.0;
   out_3153056659412666736[171] = 1.0;
   out_3153056659412666736[172] = 0.0;
   out_3153056659412666736[173] = 0.0;
   out_3153056659412666736[174] = 0.0;
   out_3153056659412666736[175] = 0.0;
   out_3153056659412666736[176] = 0.0;
   out_3153056659412666736[177] = 0.0;
   out_3153056659412666736[178] = 0.0;
   out_3153056659412666736[179] = 0.0;
   out_3153056659412666736[180] = 0.0;
   out_3153056659412666736[181] = 0.0;
   out_3153056659412666736[182] = 0.0;
   out_3153056659412666736[183] = 0.0;
   out_3153056659412666736[184] = 0.0;
   out_3153056659412666736[185] = 0.0;
   out_3153056659412666736[186] = 0.0;
   out_3153056659412666736[187] = 0.0;
   out_3153056659412666736[188] = 0.0;
   out_3153056659412666736[189] = 0.0;
   out_3153056659412666736[190] = 1.0;
   out_3153056659412666736[191] = 0.0;
   out_3153056659412666736[192] = 0.0;
   out_3153056659412666736[193] = 0.0;
   out_3153056659412666736[194] = 0.0;
   out_3153056659412666736[195] = 0.0;
   out_3153056659412666736[196] = 0.0;
   out_3153056659412666736[197] = 0.0;
   out_3153056659412666736[198] = 0.0;
   out_3153056659412666736[199] = 0.0;
   out_3153056659412666736[200] = 0.0;
   out_3153056659412666736[201] = 0.0;
   out_3153056659412666736[202] = 0.0;
   out_3153056659412666736[203] = 0.0;
   out_3153056659412666736[204] = 0.0;
   out_3153056659412666736[205] = 0.0;
   out_3153056659412666736[206] = 0.0;
   out_3153056659412666736[207] = 0.0;
   out_3153056659412666736[208] = 0.0;
   out_3153056659412666736[209] = 1.0;
   out_3153056659412666736[210] = 0.0;
   out_3153056659412666736[211] = 0.0;
   out_3153056659412666736[212] = 0.0;
   out_3153056659412666736[213] = 0.0;
   out_3153056659412666736[214] = 0.0;
   out_3153056659412666736[215] = 0.0;
   out_3153056659412666736[216] = 0.0;
   out_3153056659412666736[217] = 0.0;
   out_3153056659412666736[218] = 0.0;
   out_3153056659412666736[219] = 0.0;
   out_3153056659412666736[220] = 0.0;
   out_3153056659412666736[221] = 0.0;
   out_3153056659412666736[222] = 0.0;
   out_3153056659412666736[223] = 0.0;
   out_3153056659412666736[224] = 0.0;
   out_3153056659412666736[225] = 0.0;
   out_3153056659412666736[226] = 0.0;
   out_3153056659412666736[227] = 0.0;
   out_3153056659412666736[228] = 1.0;
   out_3153056659412666736[229] = 0.0;
   out_3153056659412666736[230] = 0.0;
   out_3153056659412666736[231] = 0.0;
   out_3153056659412666736[232] = 0.0;
   out_3153056659412666736[233] = 0.0;
   out_3153056659412666736[234] = 0.0;
   out_3153056659412666736[235] = 0.0;
   out_3153056659412666736[236] = 0.0;
   out_3153056659412666736[237] = 0.0;
   out_3153056659412666736[238] = 0.0;
   out_3153056659412666736[239] = 0.0;
   out_3153056659412666736[240] = 0.0;
   out_3153056659412666736[241] = 0.0;
   out_3153056659412666736[242] = 0.0;
   out_3153056659412666736[243] = 0.0;
   out_3153056659412666736[244] = 0.0;
   out_3153056659412666736[245] = 0.0;
   out_3153056659412666736[246] = 0.0;
   out_3153056659412666736[247] = 1.0;
   out_3153056659412666736[248] = 0.0;
   out_3153056659412666736[249] = 0.0;
   out_3153056659412666736[250] = 0.0;
   out_3153056659412666736[251] = 0.0;
   out_3153056659412666736[252] = 0.0;
   out_3153056659412666736[253] = 0.0;
   out_3153056659412666736[254] = 0.0;
   out_3153056659412666736[255] = 0.0;
   out_3153056659412666736[256] = 0.0;
   out_3153056659412666736[257] = 0.0;
   out_3153056659412666736[258] = 0.0;
   out_3153056659412666736[259] = 0.0;
   out_3153056659412666736[260] = 0.0;
   out_3153056659412666736[261] = 0.0;
   out_3153056659412666736[262] = 0.0;
   out_3153056659412666736[263] = 0.0;
   out_3153056659412666736[264] = 0.0;
   out_3153056659412666736[265] = 0.0;
   out_3153056659412666736[266] = 1.0;
   out_3153056659412666736[267] = 0.0;
   out_3153056659412666736[268] = 0.0;
   out_3153056659412666736[269] = 0.0;
   out_3153056659412666736[270] = 0.0;
   out_3153056659412666736[271] = 0.0;
   out_3153056659412666736[272] = 0.0;
   out_3153056659412666736[273] = 0.0;
   out_3153056659412666736[274] = 0.0;
   out_3153056659412666736[275] = 0.0;
   out_3153056659412666736[276] = 0.0;
   out_3153056659412666736[277] = 0.0;
   out_3153056659412666736[278] = 0.0;
   out_3153056659412666736[279] = 0.0;
   out_3153056659412666736[280] = 0.0;
   out_3153056659412666736[281] = 0.0;
   out_3153056659412666736[282] = 0.0;
   out_3153056659412666736[283] = 0.0;
   out_3153056659412666736[284] = 0.0;
   out_3153056659412666736[285] = 1.0;
   out_3153056659412666736[286] = 0.0;
   out_3153056659412666736[287] = 0.0;
   out_3153056659412666736[288] = 0.0;
   out_3153056659412666736[289] = 0.0;
   out_3153056659412666736[290] = 0.0;
   out_3153056659412666736[291] = 0.0;
   out_3153056659412666736[292] = 0.0;
   out_3153056659412666736[293] = 0.0;
   out_3153056659412666736[294] = 0.0;
   out_3153056659412666736[295] = 0.0;
   out_3153056659412666736[296] = 0.0;
   out_3153056659412666736[297] = 0.0;
   out_3153056659412666736[298] = 0.0;
   out_3153056659412666736[299] = 0.0;
   out_3153056659412666736[300] = 0.0;
   out_3153056659412666736[301] = 0.0;
   out_3153056659412666736[302] = 0.0;
   out_3153056659412666736[303] = 0.0;
   out_3153056659412666736[304] = 1.0;
   out_3153056659412666736[305] = 0.0;
   out_3153056659412666736[306] = 0.0;
   out_3153056659412666736[307] = 0.0;
   out_3153056659412666736[308] = 0.0;
   out_3153056659412666736[309] = 0.0;
   out_3153056659412666736[310] = 0.0;
   out_3153056659412666736[311] = 0.0;
   out_3153056659412666736[312] = 0.0;
   out_3153056659412666736[313] = 0.0;
   out_3153056659412666736[314] = 0.0;
   out_3153056659412666736[315] = 0.0;
   out_3153056659412666736[316] = 0.0;
   out_3153056659412666736[317] = 0.0;
   out_3153056659412666736[318] = 0.0;
   out_3153056659412666736[319] = 0.0;
   out_3153056659412666736[320] = 0.0;
   out_3153056659412666736[321] = 0.0;
   out_3153056659412666736[322] = 0.0;
   out_3153056659412666736[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7153800947270122603) {
   out_7153800947270122603[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7153800947270122603[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7153800947270122603[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7153800947270122603[3] = dt*state[12] + state[3];
   out_7153800947270122603[4] = dt*state[13] + state[4];
   out_7153800947270122603[5] = dt*state[14] + state[5];
   out_7153800947270122603[6] = state[6];
   out_7153800947270122603[7] = state[7];
   out_7153800947270122603[8] = state[8];
   out_7153800947270122603[9] = state[9];
   out_7153800947270122603[10] = state[10];
   out_7153800947270122603[11] = state[11];
   out_7153800947270122603[12] = state[12];
   out_7153800947270122603[13] = state[13];
   out_7153800947270122603[14] = state[14];
   out_7153800947270122603[15] = state[15];
   out_7153800947270122603[16] = state[16];
   out_7153800947270122603[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4850202238034264085) {
   out_4850202238034264085[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4850202238034264085[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4850202238034264085[2] = 0;
   out_4850202238034264085[3] = 0;
   out_4850202238034264085[4] = 0;
   out_4850202238034264085[5] = 0;
   out_4850202238034264085[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4850202238034264085[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4850202238034264085[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4850202238034264085[9] = 0;
   out_4850202238034264085[10] = 0;
   out_4850202238034264085[11] = 0;
   out_4850202238034264085[12] = 0;
   out_4850202238034264085[13] = 0;
   out_4850202238034264085[14] = 0;
   out_4850202238034264085[15] = 0;
   out_4850202238034264085[16] = 0;
   out_4850202238034264085[17] = 0;
   out_4850202238034264085[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4850202238034264085[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4850202238034264085[20] = 0;
   out_4850202238034264085[21] = 0;
   out_4850202238034264085[22] = 0;
   out_4850202238034264085[23] = 0;
   out_4850202238034264085[24] = 0;
   out_4850202238034264085[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4850202238034264085[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4850202238034264085[27] = 0;
   out_4850202238034264085[28] = 0;
   out_4850202238034264085[29] = 0;
   out_4850202238034264085[30] = 0;
   out_4850202238034264085[31] = 0;
   out_4850202238034264085[32] = 0;
   out_4850202238034264085[33] = 0;
   out_4850202238034264085[34] = 0;
   out_4850202238034264085[35] = 0;
   out_4850202238034264085[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4850202238034264085[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4850202238034264085[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4850202238034264085[39] = 0;
   out_4850202238034264085[40] = 0;
   out_4850202238034264085[41] = 0;
   out_4850202238034264085[42] = 0;
   out_4850202238034264085[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4850202238034264085[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4850202238034264085[45] = 0;
   out_4850202238034264085[46] = 0;
   out_4850202238034264085[47] = 0;
   out_4850202238034264085[48] = 0;
   out_4850202238034264085[49] = 0;
   out_4850202238034264085[50] = 0;
   out_4850202238034264085[51] = 0;
   out_4850202238034264085[52] = 0;
   out_4850202238034264085[53] = 0;
   out_4850202238034264085[54] = 0;
   out_4850202238034264085[55] = 0;
   out_4850202238034264085[56] = 0;
   out_4850202238034264085[57] = 1;
   out_4850202238034264085[58] = 0;
   out_4850202238034264085[59] = 0;
   out_4850202238034264085[60] = 0;
   out_4850202238034264085[61] = 0;
   out_4850202238034264085[62] = 0;
   out_4850202238034264085[63] = 0;
   out_4850202238034264085[64] = 0;
   out_4850202238034264085[65] = 0;
   out_4850202238034264085[66] = dt;
   out_4850202238034264085[67] = 0;
   out_4850202238034264085[68] = 0;
   out_4850202238034264085[69] = 0;
   out_4850202238034264085[70] = 0;
   out_4850202238034264085[71] = 0;
   out_4850202238034264085[72] = 0;
   out_4850202238034264085[73] = 0;
   out_4850202238034264085[74] = 0;
   out_4850202238034264085[75] = 0;
   out_4850202238034264085[76] = 1;
   out_4850202238034264085[77] = 0;
   out_4850202238034264085[78] = 0;
   out_4850202238034264085[79] = 0;
   out_4850202238034264085[80] = 0;
   out_4850202238034264085[81] = 0;
   out_4850202238034264085[82] = 0;
   out_4850202238034264085[83] = 0;
   out_4850202238034264085[84] = 0;
   out_4850202238034264085[85] = dt;
   out_4850202238034264085[86] = 0;
   out_4850202238034264085[87] = 0;
   out_4850202238034264085[88] = 0;
   out_4850202238034264085[89] = 0;
   out_4850202238034264085[90] = 0;
   out_4850202238034264085[91] = 0;
   out_4850202238034264085[92] = 0;
   out_4850202238034264085[93] = 0;
   out_4850202238034264085[94] = 0;
   out_4850202238034264085[95] = 1;
   out_4850202238034264085[96] = 0;
   out_4850202238034264085[97] = 0;
   out_4850202238034264085[98] = 0;
   out_4850202238034264085[99] = 0;
   out_4850202238034264085[100] = 0;
   out_4850202238034264085[101] = 0;
   out_4850202238034264085[102] = 0;
   out_4850202238034264085[103] = 0;
   out_4850202238034264085[104] = dt;
   out_4850202238034264085[105] = 0;
   out_4850202238034264085[106] = 0;
   out_4850202238034264085[107] = 0;
   out_4850202238034264085[108] = 0;
   out_4850202238034264085[109] = 0;
   out_4850202238034264085[110] = 0;
   out_4850202238034264085[111] = 0;
   out_4850202238034264085[112] = 0;
   out_4850202238034264085[113] = 0;
   out_4850202238034264085[114] = 1;
   out_4850202238034264085[115] = 0;
   out_4850202238034264085[116] = 0;
   out_4850202238034264085[117] = 0;
   out_4850202238034264085[118] = 0;
   out_4850202238034264085[119] = 0;
   out_4850202238034264085[120] = 0;
   out_4850202238034264085[121] = 0;
   out_4850202238034264085[122] = 0;
   out_4850202238034264085[123] = 0;
   out_4850202238034264085[124] = 0;
   out_4850202238034264085[125] = 0;
   out_4850202238034264085[126] = 0;
   out_4850202238034264085[127] = 0;
   out_4850202238034264085[128] = 0;
   out_4850202238034264085[129] = 0;
   out_4850202238034264085[130] = 0;
   out_4850202238034264085[131] = 0;
   out_4850202238034264085[132] = 0;
   out_4850202238034264085[133] = 1;
   out_4850202238034264085[134] = 0;
   out_4850202238034264085[135] = 0;
   out_4850202238034264085[136] = 0;
   out_4850202238034264085[137] = 0;
   out_4850202238034264085[138] = 0;
   out_4850202238034264085[139] = 0;
   out_4850202238034264085[140] = 0;
   out_4850202238034264085[141] = 0;
   out_4850202238034264085[142] = 0;
   out_4850202238034264085[143] = 0;
   out_4850202238034264085[144] = 0;
   out_4850202238034264085[145] = 0;
   out_4850202238034264085[146] = 0;
   out_4850202238034264085[147] = 0;
   out_4850202238034264085[148] = 0;
   out_4850202238034264085[149] = 0;
   out_4850202238034264085[150] = 0;
   out_4850202238034264085[151] = 0;
   out_4850202238034264085[152] = 1;
   out_4850202238034264085[153] = 0;
   out_4850202238034264085[154] = 0;
   out_4850202238034264085[155] = 0;
   out_4850202238034264085[156] = 0;
   out_4850202238034264085[157] = 0;
   out_4850202238034264085[158] = 0;
   out_4850202238034264085[159] = 0;
   out_4850202238034264085[160] = 0;
   out_4850202238034264085[161] = 0;
   out_4850202238034264085[162] = 0;
   out_4850202238034264085[163] = 0;
   out_4850202238034264085[164] = 0;
   out_4850202238034264085[165] = 0;
   out_4850202238034264085[166] = 0;
   out_4850202238034264085[167] = 0;
   out_4850202238034264085[168] = 0;
   out_4850202238034264085[169] = 0;
   out_4850202238034264085[170] = 0;
   out_4850202238034264085[171] = 1;
   out_4850202238034264085[172] = 0;
   out_4850202238034264085[173] = 0;
   out_4850202238034264085[174] = 0;
   out_4850202238034264085[175] = 0;
   out_4850202238034264085[176] = 0;
   out_4850202238034264085[177] = 0;
   out_4850202238034264085[178] = 0;
   out_4850202238034264085[179] = 0;
   out_4850202238034264085[180] = 0;
   out_4850202238034264085[181] = 0;
   out_4850202238034264085[182] = 0;
   out_4850202238034264085[183] = 0;
   out_4850202238034264085[184] = 0;
   out_4850202238034264085[185] = 0;
   out_4850202238034264085[186] = 0;
   out_4850202238034264085[187] = 0;
   out_4850202238034264085[188] = 0;
   out_4850202238034264085[189] = 0;
   out_4850202238034264085[190] = 1;
   out_4850202238034264085[191] = 0;
   out_4850202238034264085[192] = 0;
   out_4850202238034264085[193] = 0;
   out_4850202238034264085[194] = 0;
   out_4850202238034264085[195] = 0;
   out_4850202238034264085[196] = 0;
   out_4850202238034264085[197] = 0;
   out_4850202238034264085[198] = 0;
   out_4850202238034264085[199] = 0;
   out_4850202238034264085[200] = 0;
   out_4850202238034264085[201] = 0;
   out_4850202238034264085[202] = 0;
   out_4850202238034264085[203] = 0;
   out_4850202238034264085[204] = 0;
   out_4850202238034264085[205] = 0;
   out_4850202238034264085[206] = 0;
   out_4850202238034264085[207] = 0;
   out_4850202238034264085[208] = 0;
   out_4850202238034264085[209] = 1;
   out_4850202238034264085[210] = 0;
   out_4850202238034264085[211] = 0;
   out_4850202238034264085[212] = 0;
   out_4850202238034264085[213] = 0;
   out_4850202238034264085[214] = 0;
   out_4850202238034264085[215] = 0;
   out_4850202238034264085[216] = 0;
   out_4850202238034264085[217] = 0;
   out_4850202238034264085[218] = 0;
   out_4850202238034264085[219] = 0;
   out_4850202238034264085[220] = 0;
   out_4850202238034264085[221] = 0;
   out_4850202238034264085[222] = 0;
   out_4850202238034264085[223] = 0;
   out_4850202238034264085[224] = 0;
   out_4850202238034264085[225] = 0;
   out_4850202238034264085[226] = 0;
   out_4850202238034264085[227] = 0;
   out_4850202238034264085[228] = 1;
   out_4850202238034264085[229] = 0;
   out_4850202238034264085[230] = 0;
   out_4850202238034264085[231] = 0;
   out_4850202238034264085[232] = 0;
   out_4850202238034264085[233] = 0;
   out_4850202238034264085[234] = 0;
   out_4850202238034264085[235] = 0;
   out_4850202238034264085[236] = 0;
   out_4850202238034264085[237] = 0;
   out_4850202238034264085[238] = 0;
   out_4850202238034264085[239] = 0;
   out_4850202238034264085[240] = 0;
   out_4850202238034264085[241] = 0;
   out_4850202238034264085[242] = 0;
   out_4850202238034264085[243] = 0;
   out_4850202238034264085[244] = 0;
   out_4850202238034264085[245] = 0;
   out_4850202238034264085[246] = 0;
   out_4850202238034264085[247] = 1;
   out_4850202238034264085[248] = 0;
   out_4850202238034264085[249] = 0;
   out_4850202238034264085[250] = 0;
   out_4850202238034264085[251] = 0;
   out_4850202238034264085[252] = 0;
   out_4850202238034264085[253] = 0;
   out_4850202238034264085[254] = 0;
   out_4850202238034264085[255] = 0;
   out_4850202238034264085[256] = 0;
   out_4850202238034264085[257] = 0;
   out_4850202238034264085[258] = 0;
   out_4850202238034264085[259] = 0;
   out_4850202238034264085[260] = 0;
   out_4850202238034264085[261] = 0;
   out_4850202238034264085[262] = 0;
   out_4850202238034264085[263] = 0;
   out_4850202238034264085[264] = 0;
   out_4850202238034264085[265] = 0;
   out_4850202238034264085[266] = 1;
   out_4850202238034264085[267] = 0;
   out_4850202238034264085[268] = 0;
   out_4850202238034264085[269] = 0;
   out_4850202238034264085[270] = 0;
   out_4850202238034264085[271] = 0;
   out_4850202238034264085[272] = 0;
   out_4850202238034264085[273] = 0;
   out_4850202238034264085[274] = 0;
   out_4850202238034264085[275] = 0;
   out_4850202238034264085[276] = 0;
   out_4850202238034264085[277] = 0;
   out_4850202238034264085[278] = 0;
   out_4850202238034264085[279] = 0;
   out_4850202238034264085[280] = 0;
   out_4850202238034264085[281] = 0;
   out_4850202238034264085[282] = 0;
   out_4850202238034264085[283] = 0;
   out_4850202238034264085[284] = 0;
   out_4850202238034264085[285] = 1;
   out_4850202238034264085[286] = 0;
   out_4850202238034264085[287] = 0;
   out_4850202238034264085[288] = 0;
   out_4850202238034264085[289] = 0;
   out_4850202238034264085[290] = 0;
   out_4850202238034264085[291] = 0;
   out_4850202238034264085[292] = 0;
   out_4850202238034264085[293] = 0;
   out_4850202238034264085[294] = 0;
   out_4850202238034264085[295] = 0;
   out_4850202238034264085[296] = 0;
   out_4850202238034264085[297] = 0;
   out_4850202238034264085[298] = 0;
   out_4850202238034264085[299] = 0;
   out_4850202238034264085[300] = 0;
   out_4850202238034264085[301] = 0;
   out_4850202238034264085[302] = 0;
   out_4850202238034264085[303] = 0;
   out_4850202238034264085[304] = 1;
   out_4850202238034264085[305] = 0;
   out_4850202238034264085[306] = 0;
   out_4850202238034264085[307] = 0;
   out_4850202238034264085[308] = 0;
   out_4850202238034264085[309] = 0;
   out_4850202238034264085[310] = 0;
   out_4850202238034264085[311] = 0;
   out_4850202238034264085[312] = 0;
   out_4850202238034264085[313] = 0;
   out_4850202238034264085[314] = 0;
   out_4850202238034264085[315] = 0;
   out_4850202238034264085[316] = 0;
   out_4850202238034264085[317] = 0;
   out_4850202238034264085[318] = 0;
   out_4850202238034264085[319] = 0;
   out_4850202238034264085[320] = 0;
   out_4850202238034264085[321] = 0;
   out_4850202238034264085[322] = 0;
   out_4850202238034264085[323] = 1;
}
void h_4(double *state, double *unused, double *out_4636926919643642813) {
   out_4636926919643642813[0] = state[6] + state[9];
   out_4636926919643642813[1] = state[7] + state[10];
   out_4636926919643642813[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4397217264301452827) {
   out_4397217264301452827[0] = 0;
   out_4397217264301452827[1] = 0;
   out_4397217264301452827[2] = 0;
   out_4397217264301452827[3] = 0;
   out_4397217264301452827[4] = 0;
   out_4397217264301452827[5] = 0;
   out_4397217264301452827[6] = 1;
   out_4397217264301452827[7] = 0;
   out_4397217264301452827[8] = 0;
   out_4397217264301452827[9] = 1;
   out_4397217264301452827[10] = 0;
   out_4397217264301452827[11] = 0;
   out_4397217264301452827[12] = 0;
   out_4397217264301452827[13] = 0;
   out_4397217264301452827[14] = 0;
   out_4397217264301452827[15] = 0;
   out_4397217264301452827[16] = 0;
   out_4397217264301452827[17] = 0;
   out_4397217264301452827[18] = 0;
   out_4397217264301452827[19] = 0;
   out_4397217264301452827[20] = 0;
   out_4397217264301452827[21] = 0;
   out_4397217264301452827[22] = 0;
   out_4397217264301452827[23] = 0;
   out_4397217264301452827[24] = 0;
   out_4397217264301452827[25] = 1;
   out_4397217264301452827[26] = 0;
   out_4397217264301452827[27] = 0;
   out_4397217264301452827[28] = 1;
   out_4397217264301452827[29] = 0;
   out_4397217264301452827[30] = 0;
   out_4397217264301452827[31] = 0;
   out_4397217264301452827[32] = 0;
   out_4397217264301452827[33] = 0;
   out_4397217264301452827[34] = 0;
   out_4397217264301452827[35] = 0;
   out_4397217264301452827[36] = 0;
   out_4397217264301452827[37] = 0;
   out_4397217264301452827[38] = 0;
   out_4397217264301452827[39] = 0;
   out_4397217264301452827[40] = 0;
   out_4397217264301452827[41] = 0;
   out_4397217264301452827[42] = 0;
   out_4397217264301452827[43] = 0;
   out_4397217264301452827[44] = 1;
   out_4397217264301452827[45] = 0;
   out_4397217264301452827[46] = 0;
   out_4397217264301452827[47] = 1;
   out_4397217264301452827[48] = 0;
   out_4397217264301452827[49] = 0;
   out_4397217264301452827[50] = 0;
   out_4397217264301452827[51] = 0;
   out_4397217264301452827[52] = 0;
   out_4397217264301452827[53] = 0;
}
void h_10(double *state, double *unused, double *out_5938657236540492159) {
   out_5938657236540492159[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5938657236540492159[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5938657236540492159[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4739378725964853600) {
   out_4739378725964853600[0] = 0;
   out_4739378725964853600[1] = 9.8100000000000005*cos(state[1]);
   out_4739378725964853600[2] = 0;
   out_4739378725964853600[3] = 0;
   out_4739378725964853600[4] = -state[8];
   out_4739378725964853600[5] = state[7];
   out_4739378725964853600[6] = 0;
   out_4739378725964853600[7] = state[5];
   out_4739378725964853600[8] = -state[4];
   out_4739378725964853600[9] = 0;
   out_4739378725964853600[10] = 0;
   out_4739378725964853600[11] = 0;
   out_4739378725964853600[12] = 1;
   out_4739378725964853600[13] = 0;
   out_4739378725964853600[14] = 0;
   out_4739378725964853600[15] = 1;
   out_4739378725964853600[16] = 0;
   out_4739378725964853600[17] = 0;
   out_4739378725964853600[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4739378725964853600[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4739378725964853600[20] = 0;
   out_4739378725964853600[21] = state[8];
   out_4739378725964853600[22] = 0;
   out_4739378725964853600[23] = -state[6];
   out_4739378725964853600[24] = -state[5];
   out_4739378725964853600[25] = 0;
   out_4739378725964853600[26] = state[3];
   out_4739378725964853600[27] = 0;
   out_4739378725964853600[28] = 0;
   out_4739378725964853600[29] = 0;
   out_4739378725964853600[30] = 0;
   out_4739378725964853600[31] = 1;
   out_4739378725964853600[32] = 0;
   out_4739378725964853600[33] = 0;
   out_4739378725964853600[34] = 1;
   out_4739378725964853600[35] = 0;
   out_4739378725964853600[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4739378725964853600[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4739378725964853600[38] = 0;
   out_4739378725964853600[39] = -state[7];
   out_4739378725964853600[40] = state[6];
   out_4739378725964853600[41] = 0;
   out_4739378725964853600[42] = state[4];
   out_4739378725964853600[43] = -state[3];
   out_4739378725964853600[44] = 0;
   out_4739378725964853600[45] = 0;
   out_4739378725964853600[46] = 0;
   out_4739378725964853600[47] = 0;
   out_4739378725964853600[48] = 0;
   out_4739378725964853600[49] = 0;
   out_4739378725964853600[50] = 1;
   out_4739378725964853600[51] = 0;
   out_4739378725964853600[52] = 0;
   out_4739378725964853600[53] = 1;
}
void h_13(double *state, double *unused, double *out_6396932730465810687) {
   out_6396932730465810687[0] = state[3];
   out_6396932730465810687[1] = state[4];
   out_6396932730465810687[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1184943438969120026) {
   out_1184943438969120026[0] = 0;
   out_1184943438969120026[1] = 0;
   out_1184943438969120026[2] = 0;
   out_1184943438969120026[3] = 1;
   out_1184943438969120026[4] = 0;
   out_1184943438969120026[5] = 0;
   out_1184943438969120026[6] = 0;
   out_1184943438969120026[7] = 0;
   out_1184943438969120026[8] = 0;
   out_1184943438969120026[9] = 0;
   out_1184943438969120026[10] = 0;
   out_1184943438969120026[11] = 0;
   out_1184943438969120026[12] = 0;
   out_1184943438969120026[13] = 0;
   out_1184943438969120026[14] = 0;
   out_1184943438969120026[15] = 0;
   out_1184943438969120026[16] = 0;
   out_1184943438969120026[17] = 0;
   out_1184943438969120026[18] = 0;
   out_1184943438969120026[19] = 0;
   out_1184943438969120026[20] = 0;
   out_1184943438969120026[21] = 0;
   out_1184943438969120026[22] = 1;
   out_1184943438969120026[23] = 0;
   out_1184943438969120026[24] = 0;
   out_1184943438969120026[25] = 0;
   out_1184943438969120026[26] = 0;
   out_1184943438969120026[27] = 0;
   out_1184943438969120026[28] = 0;
   out_1184943438969120026[29] = 0;
   out_1184943438969120026[30] = 0;
   out_1184943438969120026[31] = 0;
   out_1184943438969120026[32] = 0;
   out_1184943438969120026[33] = 0;
   out_1184943438969120026[34] = 0;
   out_1184943438969120026[35] = 0;
   out_1184943438969120026[36] = 0;
   out_1184943438969120026[37] = 0;
   out_1184943438969120026[38] = 0;
   out_1184943438969120026[39] = 0;
   out_1184943438969120026[40] = 0;
   out_1184943438969120026[41] = 1;
   out_1184943438969120026[42] = 0;
   out_1184943438969120026[43] = 0;
   out_1184943438969120026[44] = 0;
   out_1184943438969120026[45] = 0;
   out_1184943438969120026[46] = 0;
   out_1184943438969120026[47] = 0;
   out_1184943438969120026[48] = 0;
   out_1184943438969120026[49] = 0;
   out_1184943438969120026[50] = 0;
   out_1184943438969120026[51] = 0;
   out_1184943438969120026[52] = 0;
   out_1184943438969120026[53] = 0;
}
void h_14(double *state, double *unused, double *out_693252752994661621) {
   out_693252752994661621[0] = state[6];
   out_693252752994661621[1] = state[7];
   out_693252752994661621[2] = state[8];
}
void H_14(double *state, double *unused, double *out_433976407961968298) {
   out_433976407961968298[0] = 0;
   out_433976407961968298[1] = 0;
   out_433976407961968298[2] = 0;
   out_433976407961968298[3] = 0;
   out_433976407961968298[4] = 0;
   out_433976407961968298[5] = 0;
   out_433976407961968298[6] = 1;
   out_433976407961968298[7] = 0;
   out_433976407961968298[8] = 0;
   out_433976407961968298[9] = 0;
   out_433976407961968298[10] = 0;
   out_433976407961968298[11] = 0;
   out_433976407961968298[12] = 0;
   out_433976407961968298[13] = 0;
   out_433976407961968298[14] = 0;
   out_433976407961968298[15] = 0;
   out_433976407961968298[16] = 0;
   out_433976407961968298[17] = 0;
   out_433976407961968298[18] = 0;
   out_433976407961968298[19] = 0;
   out_433976407961968298[20] = 0;
   out_433976407961968298[21] = 0;
   out_433976407961968298[22] = 0;
   out_433976407961968298[23] = 0;
   out_433976407961968298[24] = 0;
   out_433976407961968298[25] = 1;
   out_433976407961968298[26] = 0;
   out_433976407961968298[27] = 0;
   out_433976407961968298[28] = 0;
   out_433976407961968298[29] = 0;
   out_433976407961968298[30] = 0;
   out_433976407961968298[31] = 0;
   out_433976407961968298[32] = 0;
   out_433976407961968298[33] = 0;
   out_433976407961968298[34] = 0;
   out_433976407961968298[35] = 0;
   out_433976407961968298[36] = 0;
   out_433976407961968298[37] = 0;
   out_433976407961968298[38] = 0;
   out_433976407961968298[39] = 0;
   out_433976407961968298[40] = 0;
   out_433976407961968298[41] = 0;
   out_433976407961968298[42] = 0;
   out_433976407961968298[43] = 0;
   out_433976407961968298[44] = 1;
   out_433976407961968298[45] = 0;
   out_433976407961968298[46] = 0;
   out_433976407961968298[47] = 0;
   out_433976407961968298[48] = 0;
   out_433976407961968298[49] = 0;
   out_433976407961968298[50] = 0;
   out_433976407961968298[51] = 0;
   out_433976407961968298[52] = 0;
   out_433976407961968298[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4945930081934695870) {
  err_fun(nom_x, delta_x, out_4945930081934695870);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2374596305757551912) {
  inv_err_fun(nom_x, true_x, out_2374596305757551912);
}
void pose_H_mod_fun(double *state, double *out_3153056659412666736) {
  H_mod_fun(state, out_3153056659412666736);
}
void pose_f_fun(double *state, double dt, double *out_7153800947270122603) {
  f_fun(state,  dt, out_7153800947270122603);
}
void pose_F_fun(double *state, double dt, double *out_4850202238034264085) {
  F_fun(state,  dt, out_4850202238034264085);
}
void pose_h_4(double *state, double *unused, double *out_4636926919643642813) {
  h_4(state, unused, out_4636926919643642813);
}
void pose_H_4(double *state, double *unused, double *out_4397217264301452827) {
  H_4(state, unused, out_4397217264301452827);
}
void pose_h_10(double *state, double *unused, double *out_5938657236540492159) {
  h_10(state, unused, out_5938657236540492159);
}
void pose_H_10(double *state, double *unused, double *out_4739378725964853600) {
  H_10(state, unused, out_4739378725964853600);
}
void pose_h_13(double *state, double *unused, double *out_6396932730465810687) {
  h_13(state, unused, out_6396932730465810687);
}
void pose_H_13(double *state, double *unused, double *out_1184943438969120026) {
  H_13(state, unused, out_1184943438969120026);
}
void pose_h_14(double *state, double *unused, double *out_693252752994661621) {
  h_14(state, unused, out_693252752994661621);
}
void pose_H_14(double *state, double *unused, double *out_433976407961968298) {
  H_14(state, unused, out_433976407961968298);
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
