#include "Sv/dSvBgName.h"

// 0x006060C0 (name is ours)
bool IsOutdoorBgName(u32 name)
{
    return name <= BG_NAME_GRD_CAMP_1;
}

// 0x006060D0 (name is ours)
bool IsIndoorBgName(u32 name)
{
    return name - BG_NAME_IDR_ROOM_1_T_4_S < BG_NAME_NUM - BG_NAME_IDR_ROOM_1_T_4_S;
}

// the file names of the grounds (the models Bg/Outdoor/Models/<name>.bcres and Bg/Indoor/Models/<name>.bcres)
// 0x0094F4D4
const char* s_BgNameStrings[BG_NAME_NUM] = {
    "grd_F_0", // BG_NAME_GRD_F_0
    "grd_F_1", // BG_NAME_GRD_F_1
    "grd_F_2", // BG_NAME_GRD_F_2
    "grd_F_3", // BG_NAME_GRD_F_3
    "grd_F_4", // BG_NAME_GRD_F_4
    "grd_F_5", // BG_NAME_GRD_F_5
    "grd_F_6", // BG_NAME_GRD_F_6
    "grd_F_H_0", // BG_NAME_GRD_F_H_0
    "grd_F_H_1", // BG_NAME_GRD_F_H_1
    "grd_F_H_2", // BG_NAME_GRD_F_H_2
    "grd_F_O_0", // BG_NAME_GRD_F_O_0
    "grd_F_O_1", // BG_NAME_GRD_F_O_1
    "grd_F_O_2", // BG_NAME_GRD_F_O_2
    "grd_F_R_0", // BG_NAME_GRD_F_R_0
    "grd_F_R_1", // BG_NAME_GRD_F_R_1
    "grd_F_R_2", // BG_NAME_GRD_F_R_2
    "grd_F_S_0", // BG_NAME_GRD_F_S_0
    "grd_F_S_1", // BG_NAME_GRD_F_S_1
    "grd_F_S_2", // BG_NAME_GRD_F_S_2
    "grd_Re_0", // BG_NAME_GRD_RE_0
    "grd_Re_1", // BG_NAME_GRD_RE_1
    "grd_Re_2", // BG_NAME_GRD_RE_2
    "grd_Ren_0", // BG_NAME_GRD_REN_0
    "grd_Ren_1", // BG_NAME_GRD_REN_1
    "grd_Ren_2", // BG_NAME_GRD_REN_2
    "grd_Res_0", // BG_NAME_GRD_RES_0
    "grd_Res_1", // BG_NAME_GRD_RES_1
    "grd_Res_2", // BG_NAME_GRD_RES_2
    "grd_Rn_0", // BG_NAME_GRD_RN_0
    "grd_Rne_0", // BG_NAME_GRD_RNE_0
    "grd_Rne_1", // BG_NAME_GRD_RNE_1
    "grd_Rne_2", // BG_NAME_GRD_RNE_2
    "grd_Rnw_0", // BG_NAME_GRD_RNW_0
    "grd_Rnw_1", // BG_NAME_GRD_RNW_1
    "grd_Rnw_2", // BG_NAME_GRD_RNW_2
    "grd_Rse_0", // BG_NAME_GRD_RSE_0
    "grd_Rse_1", // BG_NAME_GRD_RSE_1
    "grd_Rse_2", // BG_NAME_GRD_RSE_2
    "grd_Rsw_0", // BG_NAME_GRD_RSW_0
    "grd_Rsw_1", // BG_NAME_GRD_RSW_1
    "grd_Rsw_2", // BG_NAME_GRD_RSW_2
    "grd_Rw_0", // BG_NAME_GRD_RW_0
    "grd_Rw_1", // BG_NAME_GRD_RW_1
    "grd_Rw_2", // BG_NAME_GRD_RW_2
    "grd_Rwn_0", // BG_NAME_GRD_RWN_0
    "grd_Rwn_1", // BG_NAME_GRD_RWN_1
    "grd_Rwn_2", // BG_NAME_GRD_RWN_2
    "grd_Rws_0", // BG_NAME_GRD_RWS_0
    "grd_Rws_1", // BG_NAME_GRD_RWS_1
    "grd_Rws_2", // BG_NAME_GRD_RWS_2
    "grd_Rs_0", // BG_NAME_GRD_RS_0
    "grd_Rs_1", // BG_NAME_GRD_RS_1
    "grd_Re_P_0", // BG_NAME_GRD_RE_P_0
    "grd_Re_P_1", // BG_NAME_GRD_RE_P_1
    "grd_Ren_P_0", // BG_NAME_GRD_REN_P_0
    "grd_Ren_P_1", // BG_NAME_GRD_REN_P_1
    "grd_Res_P_0", // BG_NAME_GRD_RES_P_0
    "grd_Res_P_1", // BG_NAME_GRD_RES_P_1
    "grd_Rn_P_0", // BG_NAME_GRD_RN_P_0
    "grd_Rne_P_0", // BG_NAME_GRD_RNE_P_0
    "grd_Rne_P_1", // BG_NAME_GRD_RNE_P_1
    "grd_Rnw_P_0", // BG_NAME_GRD_RNW_P_0
    "grd_Rnw_P_1", // BG_NAME_GRD_RNW_P_1
    "grd_Rse_P_0", // BG_NAME_GRD_RSE_P_0
    "grd_Rse_P_1", // BG_NAME_GRD_RSE_P_1
    "grd_Rsw_P_0", // BG_NAME_GRD_RSW_P_0
    "grd_Rsw_P_1", // BG_NAME_GRD_RSW_P_1
    "grd_Rw_P_0", // BG_NAME_GRD_RW_P_0
    "grd_Rw_P_1", // BG_NAME_GRD_RW_P_1
    "grd_Rwn_P_0", // BG_NAME_GRD_RWN_P_0
    "grd_Rwn_P_1", // BG_NAME_GRD_RWN_P_1
    "grd_Rws_P_0", // BG_NAME_GRD_RWS_P_0
    "grd_Rws_P_1", // BG_NAME_GRD_RWS_P_1
    "grd_Rs_P_0", // BG_NAME_GRD_RS_P_0
    "grd_Re_F_0", // BG_NAME_GRD_RE_F_0
    "grd_Re_F_1", // BG_NAME_GRD_RE_F_1
    "grd_Re_F_2", // BG_NAME_GRD_RE_F_2
    "grd_Rw_F_0", // BG_NAME_GRD_RW_F_0
    "grd_Rw_F_1", // BG_NAME_GRD_RW_F_1
    "grd_Rw_F_2", // BG_NAME_GRD_RW_F_2
    "grd_Ms_0", // BG_NAME_GRD_MS_0
    "grd_Ms_1", // BG_NAME_GRD_MS_1
    "grd_Ms_2", // BG_NAME_GRD_MS_2
    "grd_Ms_3", // BG_NAME_GRD_MS_3
    "grd_Mse_s_0", // BG_NAME_GRD_MSE_S_0
    "grd_Mse_s_1", // BG_NAME_GRD_MSE_S_1
    "grd_Mse_s_2", // BG_NAME_GRD_MSE_S_2
    "grd_Mse_s_E_0", // BG_NAME_GRD_MSE_S_E_0
    "grd_Mse_s_E_1", // BG_NAME_GRD_MSE_S_E_1
    "grd_Mse_s_E_2", // BG_NAME_GRD_MSE_S_E_2
    "grd_Mse_c_0", // BG_NAME_GRD_MSE_C_0
    "grd_Mse_c_1", // BG_NAME_GRD_MSE_C_1
    "grd_Mse_e_0", // BG_NAME_GRD_MSE_E_0
    "grd_Mse_e_1", // BG_NAME_GRD_MSE_E_1
    "grd_Mse_e_2", // BG_NAME_GRD_MSE_E_2
    "grd_Msw_s_0", // BG_NAME_GRD_MSW_S_0
    "grd_Msw_s_1", // BG_NAME_GRD_MSW_S_1
    "grd_Msw_s_2", // BG_NAME_GRD_MSW_S_2
    "grd_Msw_s_E_0", // BG_NAME_GRD_MSW_S_E_0
    "grd_Msw_s_E_1", // BG_NAME_GRD_MSW_S_E_1
    "grd_Msw_s_E_2", // BG_NAME_GRD_MSW_S_E_2
    "grd_Msw_c_0", // BG_NAME_GRD_MSW_C_0
    "grd_Msw_c_1", // BG_NAME_GRD_MSW_C_1
    "grd_Msw_w_0", // BG_NAME_GRD_MSW_W_0
    "grd_Msw_w_1", // BG_NAME_GRD_MSW_W_1
    "grd_Msw_w_2", // BG_NAME_GRD_MSW_W_2
    "grd_Me_0", // BG_NAME_GRD_ME_0
    "grd_Me_1", // BG_NAME_GRD_ME_1
    "grd_Me_2", // BG_NAME_GRD_ME_2
    "grd_Mw_0", // BG_NAME_GRD_MW_0
    "grd_Mw_1", // BG_NAME_GRD_MW_1
    "grd_Mw_2", // BG_NAME_GRD_MW_2
    "grd_Ms_R_0", // BG_NAME_GRD_MS_R_0
    "grd_Ms_R_1", // BG_NAME_GRD_MS_R_1
    "grd_Ms_R_2", // BG_NAME_GRD_MS_R_2
    "grd_Me_R_0", // BG_NAME_GRD_ME_R_0
    "grd_Me_R_1", // BG_NAME_GRD_ME_R_1
    "grd_Me_R_2", // BG_NAME_GRD_ME_R_2
    "grd_Mw_R_0", // BG_NAME_GRD_MW_R_0
    "grd_Mw_R_1", // BG_NAME_GRD_MW_R_1
    "grd_Mw_R_2", // BG_NAME_GRD_MW_R_2
    "grd_Mse_s_R_0", // BG_NAME_GRD_MSE_S_R_0
    "grd_Mse_s_R_1", // BG_NAME_GRD_MSE_S_R_1
    "grd_Mse_s_R_2", // BG_NAME_GRD_MSE_S_R_2
    "grd_Mse_e_R_0", // BG_NAME_GRD_MSE_E_R_0
    "grd_Mse_e_R_1", // BG_NAME_GRD_MSE_E_R_1
    "grd_Mse_e_R_2", // BG_NAME_GRD_MSE_E_R_2
    "grd_Msw_s_R_0", // BG_NAME_GRD_MSW_S_R_0
    "grd_Msw_s_R_1", // BG_NAME_GRD_MSW_S_R_1
    "grd_Msw_s_R_2", // BG_NAME_GRD_MSW_S_R_2
    "grd_Msw_w_R_0", // BG_NAME_GRD_MSW_W_R_0
    "grd_Msw_w_R_1", // BG_NAME_GRD_MSW_W_R_1
    "grd_Msw_w_R_2", // BG_NAME_GRD_MSW_W_R_2
    "grd_Ms_S_0", // BG_NAME_GRD_MS_S_0
    "grd_Ms_S_1", // BG_NAME_GRD_MS_S_1
    "grd_Ms_S_2", // BG_NAME_GRD_MS_S_2
    "grd_Me_S_0", // BG_NAME_GRD_ME_S_0
    "grd_Me_S_1", // BG_NAME_GRD_ME_S_1
    "grd_Me_S_2", // BG_NAME_GRD_ME_S_2
    "grd_Mw_S_0", // BG_NAME_GRD_MW_S_0
    "grd_Mw_S_1", // BG_NAME_GRD_MW_S_1
    "grd_Mw_S_2", // BG_NAME_GRD_MW_S_2
    "grd_Mse_s_S_0", // BG_NAME_GRD_MSE_S_S_0
    "grd_Mse_s_S_1", // BG_NAME_GRD_MSE_S_S_1
    "grd_Mse_s_S_2", // BG_NAME_GRD_MSE_S_S_2
    "grd_Mse_e_S_0", // BG_NAME_GRD_MSE_E_S_0
    "grd_Mse_e_S_1", // BG_NAME_GRD_MSE_E_S_1
    "grd_Mse_e_S_2", // BG_NAME_GRD_MSE_E_S_2
    "grd_Msw_s_S_0", // BG_NAME_GRD_MSW_S_S_0
    "grd_Msw_s_S_1", // BG_NAME_GRD_MSW_S_S_1
    "grd_Msw_s_S_2", // BG_NAME_GRD_MSW_S_S_2
    "grd_Msw_w_S_0", // BG_NAME_GRD_MSW_W_S_0
    "grd_Msw_w_S_1", // BG_NAME_GRD_MSW_W_S_1
    "grd_Msw_w_S_2", // BG_NAME_GRD_MSW_W_S_2
    "grd_Ee_0", // BG_NAME_GRD_EE_0
    "grd_Ee_A_0", // BG_NAME_GRD_EE_A_0
    "grd_Ee_R_0", // BG_NAME_GRD_EE_R_0
    "grd_Ee_M_0", // BG_NAME_GRD_EE_M_0
    "grd_En_0", // BG_NAME_GRD_EN_0
    "grd_En_C_0", // BG_NAME_GRD_EN_C_0
    "grd_Ene_0", // BG_NAME_GRD_ENE_0
    "grd_Ene_M_0", // BG_NAME_GRD_ENE_M_0
    "grd_Enw_0", // BG_NAME_GRD_ENW_0
    "grd_Enw_M_0", // BG_NAME_GRD_ENW_M_0
    "grd_Ew_0", // BG_NAME_GRD_EW_0
    "grd_Ew_A_0", // BG_NAME_GRD_EW_A_0
    "grd_Ew_R_0", // BG_NAME_GRD_EW_R_0
    "grd_Ew_M_0", // BG_NAME_GRD_EW_M_0
    "grd_En_M_0", // BG_NAME_GRD_EN_M_0
    "grd_Os_0", // BG_NAME_GRD_OS_0
    "grd_Ose_0", // BG_NAME_GRD_OSE_0
    "grd_Osw_0", // BG_NAME_GRD_OSW_0
    "grd_Oe_0", // BG_NAME_GRD_OE_0
    "grd_Ow_0", // BG_NAME_GRD_OW_0
    "grd_Onw_0", // BG_NAME_GRD_ONW_0
    "grd_On_0", // BG_NAME_GRD_ON_0
    "grd_One_0", // BG_NAME_GRD_ONE_0
    "grd_En_i_0", // BG_NAME_GRD_EN_I_0
    "grd_Ene_i_0", // BG_NAME_GRD_ENE_I_0
    "grd_Enw_i_0", // BG_NAME_GRD_ENW_I_0
    "grd_Ene_Mi_0", // BG_NAME_GRD_ENE_MI_0
    "grd_Enw_Mi_0", // BG_NAME_GRD_ENW_MI_0
    "grd_In_0", // BG_NAME_GRD_IN_0
    "grd_In_1", // BG_NAME_GRD_IN_1
    "grd_In_2", // BG_NAME_GRD_IN_2
    "grd_Ine_0", // BG_NAME_GRD_INE_0
    "grd_Ine_1", // BG_NAME_GRD_INE_1
    "grd_Ine_2", // BG_NAME_GRD_INE_2
    "grd_Ie_0", // BG_NAME_GRD_IE_0
    "grd_Ie_1", // BG_NAME_GRD_IE_1
    "grd_Ie_2", // BG_NAME_GRD_IE_2
    "grd_Ise_0", // BG_NAME_GRD_ISE_0
    "grd_Ise_1", // BG_NAME_GRD_ISE_1
    "grd_Ise_2", // BG_NAME_GRD_ISE_2
    "grd_Is_0", // BG_NAME_GRD_IS_0
    "grd_Is_1", // BG_NAME_GRD_IS_1
    "grd_Is_2", // BG_NAME_GRD_IS_2
    "grd_Isw_0", // BG_NAME_GRD_ISW_0
    "grd_Isw_1", // BG_NAME_GRD_ISW_1
    "grd_Isw_2", // BG_NAME_GRD_ISW_2
    "grd_Iw_0", // BG_NAME_GRD_IW_0
    "grd_Iw_1", // BG_NAME_GRD_IW_1
    "grd_Iw_2", // BG_NAME_GRD_IW_2
    "grd_Inw_0", // BG_NAME_GRD_INW_0
    "grd_Inw_1", // BG_NAME_GRD_INW_1
    "grd_Inw_2", // BG_NAME_GRD_INW_2
    "grd_If_0", // BG_NAME_GRD_IF_0
    "grd_If_1", // BG_NAME_GRD_IF_1
    "grd_If_2", // BG_NAME_GRD_IF_2
    "grd_If_3", // BG_NAME_GRD_IF_3
    "grd_If_4", // BG_NAME_GRD_IF_4
    "grd_If_5", // BG_NAME_GRD_IF_5
    "grd_If_H_0", // BG_NAME_GRD_IF_H_0
    "grd_If_H_1", // BG_NAME_GRD_IF_H_1
    "grd_If_H_2", // BG_NAME_GRD_IF_H_2
    "grd_F_F_0", // BG_NAME_GRD_F_F_0
    "grd_F_F_1", // BG_NAME_GRD_F_F_1
    "grd_F_F_2", // BG_NAME_GRD_F_F_2
    "grd_F_F_3", // BG_NAME_GRD_F_F_3
    "grd_F_M_0", // BG_NAME_GRD_F_M_0
    "grd_F_M_1", // BG_NAME_GRD_F_M_1
    "grd_F_M_2", // BG_NAME_GRD_F_M_2
    "grd_F_M_3", // BG_NAME_GRD_F_M_3
    "grd_F_M_4", // BG_NAME_GRD_F_M_4
    "grd_F_M_5", // BG_NAME_GRD_F_M_5
    "grd_F_M_6", // BG_NAME_GRD_F_M_6
    "grd_F_M_7", // BG_NAME_GRD_F_M_7
    "grd_F_T_0", // BG_NAME_GRD_F_T_0
    "grd_O_demo_0", // BG_NAME_GRD_O_DEMO_0
    "grd_Dtn_nw_0", // BG_NAME_GRD_DTN_NW_0
    "grd_Dtn_nw_1", // BG_NAME_GRD_DTN_NW_1
    "grd_Dtn_nc_0", // BG_NAME_GRD_DTN_NC_0
    "grd_Dtn_nc_1", // BG_NAME_GRD_DTN_NC_1
    "grd_Dtn_ne_0", // BG_NAME_GRD_DTN_NE_0
    "grd_Dtn_ne_1", // BG_NAME_GRD_DTN_NE_1
    "grd_Dtn_sw_0", // BG_NAME_GRD_DTN_SW_0
    "grd_Dtn_sw_1", // BG_NAME_GRD_DTN_SW_1
    "grd_Dtn_sc_0", // BG_NAME_GRD_DTN_SC_0
    "grd_Dtn_sc_1", // BG_NAME_GRD_DTN_SC_1
    "grd_Dtn_se_0", // BG_NAME_GRD_DTN_SE_0
    "grd_Dtn_se_1", // BG_NAME_GRD_DTN_SE_1
    "grd_Ex_c_0", // BG_NAME_GRD_EX_C_0
    "grd_Ex_n_nw_0", // BG_NAME_GRD_EX_N_NW_0
    "grd_Ex_n_ne_0", // BG_NAME_GRD_EX_N_NE_0
    "grd_Ex_n_sw_0", // BG_NAME_GRD_EX_N_SW_0
    "grd_Ex_n_se_0", // BG_NAME_GRD_EX_N_SE_0
    "grd_Ex_w_nw_0", // BG_NAME_GRD_EX_W_NW_0
    "grd_Ex_w_ne_0", // BG_NAME_GRD_EX_W_NE_0
    "grd_Ex_w_sw_0", // BG_NAME_GRD_EX_W_SW_0
    "grd_Ex_w_se_0", // BG_NAME_GRD_EX_W_SE_0
    "grd_Ex_e_nw_0", // BG_NAME_GRD_EX_E_NW_0
    "grd_Ex_e_ne_0", // BG_NAME_GRD_EX_E_NE_0
    "grd_Ex_e_sw_0", // BG_NAME_GRD_EX_E_SW_0
    "grd_Ex_e_se_0", // BG_NAME_GRD_EX_E_SE_0
    "grd_Ex_d_0", // BG_NAME_GRD_EX_D_0
    "grd_Ex_d_1", // BG_NAME_GRD_EX_D_1
    "grd_Ex_d_2", // BG_NAME_GRD_EX_D_2
    "grd_Ex_d_3", // BG_NAME_GRD_EX_D_3
    "grd_Ex_d_4", // BG_NAME_GRD_EX_D_4
    "grd_Ex_d_5", // BG_NAME_GRD_EX_D_5
    "grd_Ex_d_6", // BG_NAME_GRD_EX_D_6
    "grd_Ex_d_7", // BG_NAME_GRD_EX_D_7
    "grd_Ex_d_8", // BG_NAME_GRD_EX_D_8
    "grd_Camp_0", // BG_NAME_GRD_CAMP_0
    "grd_Camp_1", // BG_NAME_GRD_CAMP_1
    "idr_room_1T_4_s", // BG_NAME_IDR_ROOM_1_T_4_S
    "idr_room_1C_4_s", // BG_NAME_IDR_ROOM_1_C_4_S
    "idr_room_1C_6_s", // BG_NAME_IDR_ROOM_1_C_6_S
    "idr_room_1C_8_s", // BG_NAME_IDR_ROOM_1_C_8_S
    "idr_room_1C_8_su", // BG_NAME_IDR_ROOM_1_C_8_SU
    "idr_room_1C_8_swu", // BG_NAME_IDR_ROOM_1_C_8_SWU
    "idr_room_1C_8_seu", // BG_NAME_IDR_ROOM_1_C_8_SEU
    "idr_room_1C_8_nsu", // BG_NAME_IDR_ROOM_1_C_8_NSU
    "idr_room_1C_8_sud", // BG_NAME_IDR_ROOM_1_C_8_SUD
    "idr_room_1C_8_sweu", // BG_NAME_IDR_ROOM_1_C_8_SWEU
    "idr_room_1C_8_nswu", // BG_NAME_IDR_ROOM_1_C_8_NSWU
    "idr_room_1C_8_swud", // BG_NAME_IDR_ROOM_1_C_8_SWUD
    "idr_room_1C_8_nseu", // BG_NAME_IDR_ROOM_1_C_8_NSEU
    "idr_room_1C_8_seud", // BG_NAME_IDR_ROOM_1_C_8_SEUD
    "idr_room_1C_8_nsud", // BG_NAME_IDR_ROOM_1_C_8_NSUD
    "idr_room_1C_8_nsweu", // BG_NAME_IDR_ROOM_1_C_8_NSWEU
    "idr_room_1C_8_sweud", // BG_NAME_IDR_ROOM_1_C_8_SWEUD
    "idr_room_1C_8_nswud", // BG_NAME_IDR_ROOM_1_C_8_NSWUD
    "idr_room_1C_8_nseud", // BG_NAME_IDR_ROOM_1_C_8_NSEUD
    "idr_room_1C_8_nsweud", // BG_NAME_IDR_ROOM_1_C_8_NSWEUD
    "idr_room_1W_4_e", // BG_NAME_IDR_ROOM_1_W_4_E
    "idr_room_1W_6_e", // BG_NAME_IDR_ROOM_1_W_6_E
    "idr_room_1W_8_e", // BG_NAME_IDR_ROOM_1_W_8_E
    "idr_room_1E_4_w", // BG_NAME_IDR_ROOM_1_E_4_W
    "idr_room_1E_6_w", // BG_NAME_IDR_ROOM_1_E_6_W
    "idr_room_1E_8_w", // BG_NAME_IDR_ROOM_1_E_8_W
    "idr_room_1N_4_s", // BG_NAME_IDR_ROOM_1_N_4_S
    "idr_room_1N_6_s", // BG_NAME_IDR_ROOM_1_N_6_S
    "idr_room_1N_8_s", // BG_NAME_IDR_ROOM_1_N_8_S
    "idr_room_BC_4_u", // BG_NAME_IDR_ROOM_B_C_4_U
    "idr_room_BC_6_u", // BG_NAME_IDR_ROOM_B_C_6_U
    "idr_room_BC_8_u", // BG_NAME_IDR_ROOM_B_C_8_U
    "idr_room_2C_4_d", // BG_NAME_IDR_ROOM_2_C_4_D
    "idr_room_2C_6_d", // BG_NAME_IDR_ROOM_2_C_6_D
    "idr_room_2C_8_d", // BG_NAME_IDR_ROOM_2_C_8_D
    "idr_room_NPC", // BG_NAME_IDR_ROOM_N_P_C
    "idr_shop_grocery", // BG_NAME_IDR_SHOP_GROCERY
    "idr_office_A", // BG_NAME_IDR_OFFICE_A
    "idr_office_B", // BG_NAME_IDR_OFFICE_B
    "idr_office_C", // BG_NAME_IDR_OFFICE_C
    "idr_office_D", // BG_NAME_IDR_OFFICE_D
    "idr_tourdesk", // BG_NAME_IDR_TOURDESK
    "idr_flw_01", // BG_NAME_IDR_FLW_01
    "idr_flw_02", // BG_NAME_IDR_FLW_02
    "idr_recycle", // BG_NAME_IDR_RECYCLE
    "idr_shoeshop", // BG_NAME_IDR_SHOESHOP
    "idr_tailor", // BG_NAME_IDR_TAILOR
    "idr_accessory", // BG_NAME_IDR_ACCESSORY
    "idr_realestate", // BG_NAME_IDR_REALESTATE
    "idr_station_A", // BG_NAME_IDR_STATION_A
    "idr_station_B", // BG_NAME_IDR_STATION_B
    "idr_station_C", // BG_NAME_IDR_STATION_C
    "idr_station_D", // BG_NAME_IDR_STATION_D
    "idr_postoffice", // BG_NAME_IDR_POSTOFFICE
    "idr_shop_conveni", // BG_NAME_IDR_SHOP_CONVENI
    "idr_shop_super", // BG_NAME_IDR_SHOP_SUPER
    "idr_shop_homecenter", // BG_NAME_IDR_SHOP_HOMECENTER
    "idr_shop_depart_1F", // BG_NAME_IDR_SHOP_DEPART_1_F
    "idr_shop_depart_2F", // BG_NAME_IDR_SHOP_DEPART_2_F
    "idr_grace_normal", // BG_NAME_IDR_GRACE_NORMAL
    "idr_grace_bargain", // BG_NAME_IDR_GRACE_BARGAIN
    "idr_dream", // BG_NAME_IDR_DREAM
    "idr_fortune", // BG_NAME_IDR_FORTUNE
    "idr_barber", // BG_NAME_IDR_BARBER
    "idr_livehouse", // BG_NAME_IDR_LIVEHOUSE
    "idr_museum_ent", // BG_NAME_IDR_MUSEUM_ENT
    "idr_museum_fish_0", // BG_NAME_IDR_MUSEUM_FISH_0
    "idr_museum_fish_1", // BG_NAME_IDR_MUSEUM_FISH_1
    "idr_museum_fish_2", // BG_NAME_IDR_MUSEUM_FISH_2
    "idr_museum_insect_0", // BG_NAME_IDR_MUSEUM_INSECT_0
    "idr_museum_insect_1", // BG_NAME_IDR_MUSEUM_INSECT_1
    "idr_museum_insect_2", // BG_NAME_IDR_MUSEUM_INSECT_2
    "idr_museum_art_0", // BG_NAME_IDR_MUSEUM_ART_0
    "idr_museum_art_1", // BG_NAME_IDR_MUSEUM_ART_1
    "idr_museum_fossil_0", // BG_NAME_IDR_MUSEUM_FOSSIL_0
    "idr_museum_fossil_1", // BG_NAME_IDR_MUSEUM_FOSSIL_1
    "idr_museum_fossil_2", // BG_NAME_IDR_MUSEUM_FOSSIL_2
    "idr_museum_shop", // BG_NAME_IDR_MUSEUM_SHOP
    "idr_museum_p1", // BG_NAME_IDR_MUSEUM_P_1
    "idr_museum_p2", // BG_NAME_IDR_MUSEUM_P_2
    "idr_museum_p3", // BG_NAME_IDR_MUSEUM_P_3
    "idr_museum_p4", // BG_NAME_IDR_MUSEUM_P_4
    "idr_police_A", // BG_NAME_IDR_POLICE_A
    "idr_police_B", // BG_NAME_IDR_POLICE_B
    "idr_cafe", // BG_NAME_IDR_CAFE
    "idr_reset", // BG_NAME_IDR_RESET
    "idr_gallery", // BG_NAME_IDR_GALLERY
    "idr_tent", // BG_NAME_IDR_TENT
    "idr_igloo", // BG_NAME_IDR_IGLOO
    "idr_livehouse_ent", // BG_NAME_IDR_LIVEHOUSE_ENT
    "idr_photo", // BG_NAME_IDR_PHOTO
    "idr_player_select", // BG_NAME_IDR_PLAYER_SELECT
    "idr_train", // BG_NAME_IDR_TRAIN
    "idr_tent_insect", // BG_NAME_IDR_TENT_INSECT
    "idr_tent_fish", // BG_NAME_IDR_TENT_FISH
    "idr_campingcar", // BG_NAME_IDR_CAMPINGCAR
};

// 0x006060B0 (name is ours)
const char* GetBgNameString(u32 name)
{
    return s_BgNameStrings[name];
}

// the kind of an acre (Func6060E8; meaning unknown) and a kind of the ground of a block (Func6060F8; meaning unknown),
// indexed by the acre id / the bg name (361 entries each)
// 0x0094FA78
u8 g_AcreKinds[361] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3,
    4, 4, 4, 8, 8, 8, 9, 9, 9, 10, 10, 10, 11, 12, 12, 12,
    13, 13, 13, 14, 14, 14, 15, 15, 15, 16, 16, 16, 17, 17, 17, 18,
    18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 24, 24, 25, 25, 26,
    26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 32, 32, 32, 33, 33, 33,
    34, 34, 34, 34, 35, 35, 35, 36, 36, 36, 37, 37, 38, 38, 38, 39,
    39, 39, 40, 40, 40, 41, 41, 42, 42, 42, 43, 43, 43, 44, 44, 44,
    45, 45, 45, 46, 46, 46, 47, 47, 47, 48, 48, 48, 49, 49, 49, 50,
    50, 50, 51, 51, 51, 52, 52, 52, 53, 53, 53, 54, 54, 54, 55, 55,
    55, 56, 56, 56, 57, 57, 57, 58, 58, 58, 59, 60, 61, 62, 63, 64,
    65, 66, 67, 68, 69, 70, 71, 72, 78, 79, 80, 81, 82, 83, 84, 85,
    86, 73, 74, 75, 76, 77, 88, 88, 88, 89, 89, 89, 90, 90, 90, 91,
    91, 91, 92, 92, 92, 93, 93, 93, 94, 94, 94, 95, 95, 95, 96, 96,
    96, 96, 96, 96, 97, 97, 97, 5, 5, 5, 5, 6, 6, 6, 6, 6,
    6, 6, 6, 7, 87, 98, 98, 99, 99, 100, 100, 101, 101, 102, 102, 103,
    103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 117,
    117, 117, 117, 117, 117, 117, 117, 118, 118, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119, 119,
    119, 119, 119, 119, 119, 119, 119, 119, 119,
};

// 0x0094FBE1
u8 g_BgGroundKinds[361] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 3,
    4, 4, 4, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 10, 10, 10, 10, 10, 10,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 14, 15, 14, 14, 14, 14,
    14, 14, 14, 14, 14, 15, 14, 14, 14, 16, 16, 16, 16, 16, 16, 16,
    16, 14, 14, 14, 14, 14, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
    17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
    17, 17, 17, 17, 17, 17, 17, 5, 5, 5, 5, 6, 6, 6, 6, 6,
    6, 6, 6, 7, 16, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18,
    18, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 15, 15, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20,
};

// 0x006060E8
u8 Func6060E8(u16 acre)
{
    return g_AcreKinds[acre];
}

// 0x006060F8
u8 Func6060F8(u16 bgName)
{
    return g_BgGroundKinds[bgName];
}
