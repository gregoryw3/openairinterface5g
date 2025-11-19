/*
 * Licensed to the OpenAirInterface (OAI) Software Alliance under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.
 * The OpenAirInterface Software Alliance licenses this file to You under
 * the OAI Public License, Version 1.1  (the "License"); you may not use this file
 * except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.openairinterface.org/?page_id=698
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *-------------------------------------------------------------------------------
 * For more information about the OpenAirInterface (OAI) Software Alliance:
 *      contact@openairinterface.org
 */

#ifndef F1AP_MESSAGES_TYPES_H_
#define F1AP_MESSAGES_TYPES_H_

#include <netinet/in.h>
#include <netinet/sctp.h>
#include "common/5g_platform_types.h"
#include "common/platform_constants.h"
#include "common/utils/ds/byte_array.h"

//-------------------------------------------------------------------------------------------//
// Defines to access message fields.

#define F1AP_CU_SCTP_REQ(mSGpTR)                   (mSGpTR)->ittiMsg.f1ap_cu_sctp_req

#define F1AP_DU_REGISTER_REQ(mSGpTR)               (mSGpTR)->ittiMsg.f1ap_du_register_req

#define F1AP_RESET(mSGpTR)                         (mSGpTR)->ittiMsg.f1ap_reset
#define F1AP_RESET_ACK(mSGpTR)                         (mSGpTR)->ittiMsg.f1ap_reset_ack

#define F1AP_SETUP_REQ(mSGpTR)                     (mSGpTR)->ittiMsg.f1ap_setup_req
#define F1AP_SETUP_RESP(mSGpTR)                    (mSGpTR)->ittiMsg.f1ap_setup_resp
#define F1AP_GNB_CU_CONFIGURATION_UPDATE(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_gnb_cu_configuration_update
#define F1AP_GNB_CU_CONFIGURATION_UPDATE_ACKNOWLEDGE(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_gnb_cu_configuration_update_acknowledge
#define F1AP_GNB_CU_CONFIGURATION_UPDATE_FAILURE(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_gnb_cu_configuration_update_failure
#define F1AP_GNB_DU_CONFIGURATION_UPDATE(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_gnb_du_configuration_update
#define F1AP_GNB_DU_CONFIGURATION_UPDATE_ACKNOWLEDGE(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_gnb_du_configuration_update_acknowledge
#define F1AP_GNB_DU_CONFIGURATION_UPDATE_FAILURE(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_gnb_du_configuration_update_failure

#define F1AP_SETUP_FAILURE(mSGpTR)                 (mSGpTR)->ittiMsg.f1ap_setup_failure

#define F1AP_LOST_CONNECTION(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_lost_connection

#define F1AP_INITIAL_UL_RRC_MESSAGE(mSGpTR)        (mSGpTR)->ittiMsg.f1ap_initial_ul_rrc_message
#define F1AP_UL_RRC_MESSAGE(mSGpTR)                (mSGpTR)->ittiMsg.f1ap_ul_rrc_message
#define F1AP_UE_CONTEXT_SETUP_REQ(mSGpTR)          (mSGpTR)->ittiMsg.f1ap_ue_context_setup_req
#define F1AP_UE_CONTEXT_SETUP_RESP(mSGpTR)         (mSGpTR)->ittiMsg.f1ap_ue_context_setup_resp
#define F1AP_UE_CONTEXT_MODIFICATION_REQ(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_ue_context_mod_req
#define F1AP_UE_CONTEXT_MODIFICATION_RESP(mSGpTR)  (mSGpTR)->ittiMsg.f1ap_ue_context_modification_resp
#define F1AP_UE_CONTEXT_MODIFICATION_FAIL(mSGpTR)  (mSGpTR)->ittiMsg.f1ap_ue_context_modification_fail
#define F1AP_UE_CONTEXT_MODIFICATION_REQUIRED(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_ue_context_modification_required
#define F1AP_UE_CONTEXT_MODIFICATION_CONFIRM(mSGpTR)  (mSGpTR)->ittiMsg.f1ap_ue_context_modification_confirm
#define F1AP_UE_CONTEXT_MODIFICATION_REFUSE(mSGpTR)  (mSGpTR)->ittiMsg.f1ap_ue_context_modification_refuse

#define F1AP_DL_RRC_MESSAGE(mSGpTR)                (mSGpTR)->ittiMsg.f1ap_dl_rrc_message
#define F1AP_UE_CONTEXT_RELEASE_REQ(mSGpTR)        (mSGpTR)->ittiMsg.f1ap_ue_context_release_req
#define F1AP_UE_CONTEXT_RELEASE_CMD(mSGpTR)        (mSGpTR)->ittiMsg.f1ap_ue_context_release_cmd
#define F1AP_UE_CONTEXT_RELEASE_COMPLETE(mSGpTR)   (mSGpTR)->ittiMsg.f1ap_ue_context_release_complete

#define F1AP_PAGING_IND(mSGpTR)                    (mSGpTR)->ittiMsg.f1ap_paging_ind

#define F1AP_POSITIONING_INFORMATION_REQ(mSGpTR) (mSGpTR)->ittiMsg.f1ap_positioning_information_req

/* Length of the transport layer address string
 * 160 bits / 8 bits by char.
 */
#define F1AP_TRANSPORT_LAYER_ADDRESS_SIZE (160 / 8)

#define F1AP_MAX_NB_CU_IP_ADDRESS 10

// Note this should be 512 from maxval in 38.473
#define F1AP_MAX_NB_CELLS 2

#define F1AP_MAX_NO_OF_TNL_ASSOCIATIONS 32
#define F1AP_MAX_NO_UE_ID 1024

#define F1AP_MAX_NO_OF_INDIVIDUAL_CONNECTIONS_TO_RESET 65536
/* 9.3.1.42 of 3GPP TS 38.473 - gNB-CU System Information */
#define F1AP_MAX_NO_SIB_TYPES 32

typedef struct f1ap_net_config_t {
  char *CU_f1_ip_address;
  char *DU_f1c_ip_address;
  char *DU_f1u_ip_address;
  uint16_t CUport;
  uint16_t DUport;
} f1ap_net_config_t;

typedef struct f1ap_cp_tnl_s {
  in_addr_t tl_address; // currently only IPv4 supported
  uint16_t port;
} f1ap_cp_tnl_t;

typedef enum f1ap_mode_t { F1AP_MODE_TDD = 0, F1AP_MODE_FDD = 1 } f1ap_mode_t;

typedef struct f1ap_nr_frequency_info_t {
  uint32_t arfcn;
  int band;
} f1ap_nr_frequency_info_t;

typedef struct f1ap_transmission_bandwidth_t {
  uint8_t scs;
  uint16_t nrb;
} f1ap_transmission_bandwidth_t;

typedef struct f1ap_fdd_info_t {
  f1ap_nr_frequency_info_t ul_freqinfo;
  f1ap_nr_frequency_info_t dl_freqinfo;
  f1ap_transmission_bandwidth_t ul_tbw;
  f1ap_transmission_bandwidth_t dl_tbw;
} f1ap_fdd_info_t;

typedef struct f1ap_tdd_info_t {
  f1ap_nr_frequency_info_t freqinfo;
  f1ap_transmission_bandwidth_t tbw;
} f1ap_tdd_info_t;

typedef struct f1ap_served_cell_info_t {
  // NR CGI
  plmn_id_t plmn;
  uint64_t nr_cellid; // NR Global Cell Id

  // NR Physical Cell Ids
  uint16_t nr_pci;

  /* Tracking area code */
  uint32_t *tac;

  // Number of slice support items (max 16, could be increased to as much as 1024)
  uint16_t num_ssi;
  nssai_t nssai[MAX_NUM_SLICES];

  f1ap_mode_t mode;
  union {
    f1ap_fdd_info_t fdd;
    f1ap_tdd_info_t tdd;
  };

  uint8_t *measurement_timing_config;
  int measurement_timing_config_len;
} f1ap_served_cell_info_t;

typedef struct f1ap_gnb_du_system_info_t {
  uint8_t *mib;
  int mib_length;
  uint8_t *sib1;
  int sib1_length;
} f1ap_gnb_du_system_info_t;

typedef struct f1ap_setup_req_s {
  /// ulong transaction id
  uint64_t transaction_id;

  // F1_Setup_Req payload
  uint64_t gNB_DU_id;
  char *gNB_DU_name;

  /// rrc version
  uint8_t rrc_ver[3];

  /// number of DU cells available
  uint16_t num_cells_available; //0< num_cells_available <= 512;
  struct {
    f1ap_served_cell_info_t info;
    f1ap_gnb_du_system_info_t *sys_info;
  } cell[F1AP_MAX_NB_CELLS];
} f1ap_setup_req_t;

typedef struct f1ap_du_register_req_t {
  f1ap_setup_req_t setup_req;
  f1ap_net_config_t net_config;
} f1ap_du_register_req_t;

typedef struct f1ap_sib_msg_t {
  /// RRC container with system information owned by gNB-CU
  uint8_t *SI_container;
  int SI_container_length;
  /// SIB block type, e.g. 2 for sibType2
  int SI_type;
} f1ap_sib_msg_t;

typedef struct served_cells_to_activate_s {
  plmn_id_t plmn;
  // NR Global Cell Id
  uint64_t nr_cellid;
  /// NRPCI [int 0..1007]
  uint16_t nrpci;
  /// num SI messages per DU cell
  uint8_t num_SI;
  /// gNB-CU System Information message (up to 32 messages per cell)
  f1ap_sib_msg_t SI_msg[F1AP_MAX_NO_SIB_TYPES];
} served_cells_to_activate_t;

typedef struct f1ap_setup_resp_s {
  /// ulong transaction id
  uint64_t transaction_id;
  /// string holding gNB_CU_name
  char     *gNB_CU_name;
  /// number of DU cells to activate
  uint16_t num_cells_to_activate; //0< num_cells_to_activate <= 512;
  served_cells_to_activate_t cells_to_activate[F1AP_MAX_NB_CELLS];

  /// rrc version
  uint8_t rrc_ver[3];

} f1ap_setup_resp_t;

typedef struct f1ap_gnb_cu_configuration_update_s {
  /// Transaction ID
  uint64_t transaction_id;
  /// number of DU cells to activate
  uint16_t num_cells_to_activate; //0< num_cells_to_activate/mod <= 512;
  served_cells_to_activate_t cells_to_activate[F1AP_MAX_NB_CELLS];
} f1ap_gnb_cu_configuration_update_t;

typedef struct f1ap_setup_failure_s {
  uint16_t cause;
  uint16_t time_to_wait;
  uint16_t criticality_diagnostics;
  /// Transaction ID (M)
  uint64_t transaction_id;
} f1ap_setup_failure_t;

typedef struct f1ap_gnb_cu_configuration_update_acknowledge_s {
  uint64_t transaction_id;
  // Cells Failed to be Activated List
  uint16_t num_cells_failed_to_be_activated;
  struct {
    // NR CGI
    plmn_id_t plmn;
    uint64_t nr_cellid;
    uint16_t cause;
  } cells_failed_to_be_activated[F1AP_MAX_NB_CELLS];
  int have_criticality;
  uint16_t criticality_diagnostics;
  // gNB-CU TNL Association Setup List
  uint16_t noofTNLAssociations_to_setup;
  f1ap_cp_tnl_t tnlAssociations_to_setup[F1AP_MAX_NO_OF_TNL_ASSOCIATIONS];
  // gNB-CU TNL Association Failed to Setup List
  uint16_t noofTNLAssociations_failed;
  f1ap_cp_tnl_t tnlAssociations_failed[F1AP_MAX_NO_OF_TNL_ASSOCIATIONS];
  // Dedicated SI Delivery Needed UE List
  uint16_t noofDedicatedSIDeliveryNeededUEs;
  struct {
    uint32_t gNB_CU_ue_id;
    // NR CGI
    plmn_id_t ue_plmn;
    uint64_t ue_nr_cellid;
  } dedicatedSIDeliveryNeededUEs[F1AP_MAX_NO_UE_ID];
} f1ap_gnb_cu_configuration_update_acknowledge_t;

typedef struct f1ap_gnb_cu_configuration_update_failure_s {
  uint16_t cause;
  uint16_t time_to_wait;
  uint16_t criticality_diagnostics; 
} f1ap_gnb_cu_configuration_update_failure_t;

typedef struct f1ap_cell_status_t {
  // NR CGI
  plmn_id_t plmn;
  uint64_t nr_cellid; // NR Global Cell Id
  enum { F1AP_STATE_IN_SERVICE, F1AP_STATE_OUT_OF_SERVICE} service_state;
} f1ap_cell_status_t;

/*DU configuration messages*/
typedef struct f1ap_gnb_du_configuration_update_s {
  /*TODO UPDATE TO SUPPORT DU CONFIG*/

  /* Transaction ID */
  uint64_t transaction_id;
  /// int cells_to_add
  uint16_t num_cells_to_add;
  struct {
    f1ap_served_cell_info_t info;
    f1ap_gnb_du_system_info_t *sys_info;
  } cell_to_add[F1AP_MAX_NB_CELLS];

  /// int cells_to_modify
  uint16_t num_cells_to_modify;
  struct {
    plmn_id_t old_plmn;
    uint64_t old_nr_cellid; // NR Global Cell Id
    f1ap_served_cell_info_t info;
    f1ap_gnb_du_system_info_t *sys_info;
  } cell_to_modify[F1AP_MAX_NB_CELLS];

  /// int cells_to_delete
  uint16_t num_cells_to_delete;
  struct {
    // NR CGI
    plmn_id_t plmn;
    uint64_t nr_cellid; // NR Global Cell Id
  } cell_to_delete[F1AP_MAX_NB_CELLS];

  f1ap_cell_status_t status[F1AP_MAX_NB_CELLS];
  int num_status;

  /// gNB-DU unique ID, at least within a gNB-CU (0 .. 2^36 - 1)
  uint64_t *gNB_DU_ID;
} f1ap_gnb_du_configuration_update_t;

typedef struct f1ap_gnb_du_configuration_update_acknowledge_s {
  /// ulong transaction id
  uint64_t transaction_id;
  /// number of DU cells to activate
  uint16_t num_cells_to_activate; // 0< num_cells_to_activate <= 512;
  served_cells_to_activate_t cells_to_activate[F1AP_MAX_NB_CELLS];
} f1ap_gnb_du_configuration_update_acknowledge_t;

typedef struct f1ap_gnb_du_configuration_update_failure_s {
  /*TODO UPDATE TO SUPPORT DU CONFIG*/
  uint16_t cause;
  uint16_t time_to_wait;
  uint16_t criticality_diagnostics;
} f1ap_gnb_du_configuration_update_failure_t;

typedef struct f1ap_dl_rrc_message_s {

  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;
  uint32_t *old_gNB_DU_ue_id;
  uint8_t  srb_id;
  uint8_t  execute_duplication;
  uint8_t *rrc_container;
  int      rrc_container_length;
  union {
    // both map 0..255 => 1..256
    uint8_t en_dc;
    uint8_t ngran;
  } RAT_frequency_priority_information;
} f1ap_dl_rrc_message_t;

typedef struct f1ap_initial_ul_rrc_message_s {
  uint32_t gNB_DU_ue_id;
  plmn_id_t plmn;
  /// nr cell id
  uint64_t nr_cellid;
  /// crnti
  uint16_t crnti;
  uint8_t *rrc_container;
  int      rrc_container_length;
  uint8_t *du2cu_rrc_container;
  int      du2cu_rrc_container_length;
  uint8_t transaction_id;
} f1ap_initial_ul_rrc_message_t;

typedef struct f1ap_ul_rrc_message_s {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;
  uint8_t  srb_id;
  uint8_t *rrc_container;
  int      rrc_container_length;
} f1ap_ul_rrc_message_t;

typedef struct f1ap_up_tnl_s {
  in_addr_t tl_address; // currently only IPv4 supported
  uint32_t teid;
} f1ap_up_tnl_t;

typedef enum preemption_capability_e {
  SHALL_NOT_TRIGGER_PREEMPTION,
  MAY_TRIGGER_PREEMPTION,
} preemption_capability_t;

typedef enum preemption_vulnerability_e {
  NOT_PREEMPTABLE,
  PREEMPTABLE,
} preemption_vulnerability_t;

typedef enum f1ap_rlc_mode_t { F1AP_RLC_MODE_AM, F1AP_RLC_MODE_UM_BIDIR, F1AP_RLC_UM_UNI_UL, F1AP_RLC_UM_UNI_DL } f1ap_rlc_mode_t;

typedef struct f1ap_cu_to_du_rrc_info_s {
  byte_array_t *cg_configinfo;
  byte_array_t *ue_cap;
  byte_array_t *meas_config;
  byte_array_t *meas_timing_config;
  byte_array_t *ho_prep_info;
} f1ap_cu_to_du_rrc_info_t;

typedef struct f1ap_du_to_cu_rrc_info_t {
  byte_array_t cell_group_config;
  byte_array_t *meas_gap_config;
} f1ap_du_to_cu_rrc_info_t;

typedef struct du_to_cu_rrc_information_s {
  uint8_t * cellGroupConfig;
  uint32_t  cellGroupConfig_length;
  uint8_t * measGapConfig;
  uint32_t  measGapConfig_length;
  uint8_t * requestedP_MaxFR1;
  uint32_t  requestedP_MaxFR1_length;
}du_to_cu_rrc_information_t;

typedef enum ReconfigurationCompl_e {
  RRCreconf_info_not_present = 0,
  RRCreconf_failure          = 1,
  RRCreconf_success          = 2,
} ReconfigurationCompl_t;

typedef enum TransmActionInd_e {
  TransmActionInd_STOP,
  TransmActionInd_RESTART,
} TransmActionInd_t;

typedef enum lower_layer_status_e {
  LOWER_LAYERS_SUSPEND,
  LOWER_LAYERS_RESUME,
} lower_layer_status_t;

typedef struct f1ap_srb_to_setup_t {
  int id;
} f1ap_srb_to_setup_t;

typedef struct f1ap_srb_setup_t {
  int id;
  int lcid;
} f1ap_srb_setup_t;

/// 9.3.1.52 Packet Error Rate
typedef struct f1ap_per_t {
  uint8_t scalar;
  uint8_t exponent;
} f1ap_per_t;

// 9.3.1.49 Non-Dynamic 5QI Descriptor
typedef struct f1ap_nondynamic_5qi_t {
  int fiveQI;
} f1ap_nondynamic_5qi_t;

// 9.3.1.47 Dynamic 5QI Descriptor
typedef struct f1ap_dynamic_5qi_t {
  int prio; /// QoS Priority Level
  int pdb; /// Packet Delay Budget
  f1ap_per_t per; /// Packet Error Rate
  bool *delay_critical; /// Delay Critical
  int *avg_win; /// Averaging Window
} f1ap_dynamic_5qi_t;

typedef struct f1ap_arp_t {
  uint16_t prio;
  preemption_capability_t preempt_cap;
  preemption_vulnerability_t preempt_vuln;
} f1ap_arp_t;

// 9.3.1.45 QoS Flow Level QoS Parameters
typedef struct f1ap_qos_flow_param_t {
  fiveQI_t qos_type;
  union {
    f1ap_nondynamic_5qi_t nondyn;
    f1ap_dynamic_5qi_t dyn;
  };
  f1ap_arp_t arp;
} f1ap_qos_flow_param_t;

// in 9.2.2.1 Flows Mapped to DRB Item
typedef struct f1ap_drb_flows_mapped_t {
  int qfi;
  f1ap_qos_flow_param_t param;
} f1ap_drb_flows_mapped_t;

/// in 9.2.2.1 DRB Info in UE Context Setup Request
typedef struct f1ap_drb_info_nr_t {
  f1ap_qos_flow_param_t drb_qos;
  nssai_t nssai;
  int flows_len;
  f1ap_drb_flows_mapped_t *flows;
} f1ap_drb_info_nr_t;

typedef enum { F1AP_PDCP_SN_12B, F1AP_PDCP_SN_18B } f1ap_pdcp_sn_len_t;
/// in 9.2.2.1 DRB to Be Setup Item IEs
typedef struct f1ap_drb_to_setup_t {
  int id;
  enum { F1AP_QOS_CHOICE_EUTRAN, F1AP_QOS_CHOICE_NR } qos_choice;
  union {
    // eutran not implemented
    f1ap_drb_info_nr_t nr;
  };
  int up_ul_tnl_len;
  f1ap_up_tnl_t up_ul_tnl[2];
  f1ap_rlc_mode_t rlc_mode;
  f1ap_pdcp_sn_len_t *dl_pdcp_sn_len; // in setup mandatory, in setupmod optional
  f1ap_pdcp_sn_len_t *ul_pdcp_sn_len;
} f1ap_drb_to_setup_t;

typedef struct f1ap_drb_setup_t {
  int id;
  int *lcid;
  int up_dl_tnl_len;
  f1ap_up_tnl_t up_dl_tnl[2];
} f1ap_drb_setup_t;

typedef struct f1ap_drb_to_release_t {
  int id;
} f1ap_drb_to_release_t;

typedef struct f1ap_ue_context_setup_req_s {
  uint32_t gNB_CU_ue_id;
  uint32_t *gNB_DU_ue_id;

  plmn_id_t plmn;
  uint64_t nr_cellid;
  uint8_t servCellIndex;

  f1ap_cu_to_du_rrc_info_t cu_to_du_rrc_info;

  int srbs_len;
  f1ap_srb_to_setup_t *srbs;

  int drbs_len;
  f1ap_drb_to_setup_t *drbs;

  byte_array_t *rrc_container;

  uint64_t *gnb_du_ue_agg_mbr_ul; // C-ifDRBSetup
} f1ap_ue_context_setup_req_t;

typedef struct f1ap_ue_context_setup_resp_s {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;

  f1ap_du_to_cu_rrc_info_t du_to_cu_rrc_info;

  uint16_t *crnti;

  int drbs_len;
  f1ap_drb_setup_t *drbs;

  int srbs_len;
  f1ap_srb_setup_t *srbs;
} f1ap_ue_context_setup_resp_t;

typedef struct f1ap_ue_context_mod_req_t {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;

  plmn_id_t *plmn;
  uint64_t *nr_cellid;
  uint8_t *servCellIndex;

  f1ap_cu_to_du_rrc_info_t *cu_to_du_rrc_info;

  TransmActionInd_t *transm_action_ind;
  ReconfigurationCompl_t *reconfig_compl;

  byte_array_t *rrc_container;

  int srbs_len;
  f1ap_srb_to_setup_t *srbs; // reuse the same type as for setup; there is a
                             // list for SRB modification

  int drbs_len;
  f1ap_drb_to_setup_t *drbs; // as for SRBs

  int drbs_rel_len;
  f1ap_drb_to_release_t *drbs_rel;

  lower_layer_status_t *status;
} f1ap_ue_context_mod_req_t;

typedef struct f1ap_ue_context_mod_resp {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;

  f1ap_du_to_cu_rrc_info_t *du_to_cu_rrc_info;

  int drbs_len;
  f1ap_drb_setup_t *drbs;

  int srbs_len;
  f1ap_srb_setup_t *srbs;
} f1ap_ue_context_mod_resp_t;

typedef enum F1ap_Cause_e {
  F1AP_CAUSE_NOTHING,  /* No components present */
  F1AP_CAUSE_RADIO_NETWORK,
  F1AP_CAUSE_TRANSPORT,
  F1AP_CAUSE_PROTOCOL,
  F1AP_CAUSE_MISC,
} f1ap_Cause_t;

typedef struct f1ap_ue_context_modif_required_t {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;
  du_to_cu_rrc_information_t *du_to_cu_rrc_information;
  f1ap_Cause_t cause;
  long cause_value;
} f1ap_ue_context_modif_required_t;

typedef struct f1ap_ue_context_modif_confirm_t {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;
  uint8_t *rrc_container;
  int      rrc_container_length;
} f1ap_ue_context_modif_confirm_t;

typedef struct f1ap_ue_context_modif_refuse_t {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;
  f1ap_Cause_t cause;
  long cause_value;
} f1ap_ue_context_modif_refuse_t;

typedef struct f1ap_ue_context_rel_req_t {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;
  f1ap_Cause_t cause;
  long cause_value;
} f1ap_ue_context_rel_req_t;

typedef struct f1ap_ue_context_rel_cmd_t {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;
  f1ap_Cause_t cause;
  long cause_value;

  byte_array_t *rrc_container;
  int *srb_id; // C-ifRRCContainer

  uint32_t *old_gNB_DU_ue_id; // if after reestablishment request
} f1ap_ue_context_rel_cmd_t;

typedef struct f1ap_ue_context_rel_cplt_t {
  uint32_t gNB_CU_ue_id;
  uint32_t gNB_DU_ue_id;
} f1ap_ue_context_rel_cplt_t;

typedef struct f1ap_paging_ind_s {
  uint16_t ueidentityindexvalue;
  uint64_t fiveg_s_tmsi;
  uint8_t  fiveg_s_tmsi_length;
  plmn_id_t plmn;
  uint64_t nr_cellid;
  uint8_t  paging_drx;
} f1ap_paging_ind_t;

typedef struct f1ap_lost_connection_t {
  int dummy;
} f1ap_lost_connection_t;

typedef enum F1AP_ResetType_e {
  F1AP_RESET_ALL,
  F1AP_RESET_PART_OF_F1_INTERFACE
} f1ap_ResetType_t;

typedef struct f1ap_ue_to_reset_t {
  uint32_t *gNB_CU_ue_id;
  uint32_t *gNB_DU_ue_id;
} f1ap_ue_to_reset_t;

typedef struct f1ap_reset_t {
  uint64_t          transaction_id;
  f1ap_Cause_t      cause;
  long              cause_value;
  f1ap_ResetType_t  reset_type;
  int num_ue_to_reset;
  f1ap_ue_to_reset_t *ue_to_reset; // array of num_ue_to_reset elements
} f1ap_reset_t;

typedef struct f1ap_reset_ack_t {
  uint64_t transaction_id;
  int num_ue_to_reset;
  f1ap_ue_to_reset_t *ue_to_reset; // array of num_ue_to_reset elements
  //uint16_t criticality_diagnostics; // not implemented as of now
} f1ap_reset_ack_t;

/* Structure of Position Information Transfer related NRPPA messages */
/*NRPPA IE*/
/* IE structures for Positioning related messages as per TS 38.473 V16.3.1*/
/*typedef struct nrppa_f1ap_info_s {
  uint32_t nrppa_transaction_id;
  instance_t instance;
  int32_t gNB_ue_ngap_id;
  int64_t amf_ue_ngap_id;
  uint16_t ue_rnti;
  // routing ID
  uint8_t *routing_id_buffer;
  uint32_t routing_id_length; // Length of the octet string
  // ngap_routing_id_t routing_id;
} nrppa_f1ap_info_t;*/

typedef union f1ap_bandwidth_srs_c {
  uint8_t fR1; // (M)
  uint8_t fR2; // (M)
} f1ap_bandwidth_srs_u;

typedef enum f1ap_bandwidth_srs_e {
  f1ap_bandwidth_srs_pr_nothing,
  f1ap_bandwidth_srs_pr_fR1,
  f1ap_bandwidth_srs_pr_fR2
} f1ap_bandwidth_srs_pr;

typedef struct f1ap_bandwidth_srs_s {
  f1ap_bandwidth_srs_pr present;
  f1ap_bandwidth_srs_u choice;
} f1ap_bandwidth_srs_t;

typedef struct f1ap_periodicity_list_item_s {
  uint8_t
      periodicitySRS; // milli seconds(ms) 0.125= 0, 0.25=1,
                      // 0.5=2,0.625=3,1=4,1.25=5,2=6,2.5=7,4=8,5=9,8=10,ms10=11,ms16=12,20=13,32=14,40=15,64=16,80=17,160=18,320=19,640=20,1280=
                      // 21,2560=22,5120=23,10240=24
} f1ap_periodicity_list_item_t;

typedef struct f1ap_periodicity_list_s { // A_SEQUENCE_OF(struct F1AP_PeriodicityList_Item) list;
  f1ap_periodicity_list_item_t *f1ap_periodicity_list_item;
  uint32_t periodicity_list_length;
} f1ap_periodicity_list_t;

typedef struct f1ap_nzp_csi_rs_resource_id_s {
  uint8_t nzp_csi_rs_resource_id;
} f1ap_nzp_csi_rs_resource_id_t;

typedef struct f1ap_ssb_s {
  uint16_t pCI_NR;
  uint8_t ssb_index;
} f1ap_ssb_t;

typedef struct f1ap_srs_resource_id_s {
  uint8_t srs_resource_id;
} f1ap_srs_resource_id_t;

typedef struct f1ap_srs_pos_resource_id_s {
  uint8_t srs_pos_resource_id;
} f1ap_srs_pos_resource_id_t;

typedef struct f1ap_dl_prs_s {
  uint8_t prsid;
  uint8_t dl_PRSResourceSetID;
  uint8_t dl_PRSResourceID; // OPTIONAL
} f1ap_dl_prs_t;

typedef union f1ap_reference_signal_c {
  f1ap_nzp_csi_rs_resource_id_t nZP_CSI_RS; // typedef long      F1AP_NZP_CSI_RS_ResourceID_t;
  f1ap_ssb_t sSB;
  f1ap_srs_resource_id_t sRS;
  f1ap_srs_pos_resource_id_t positioningSRS;
  f1ap_dl_prs_t dL_PRS;
} f1ap_reference_signal_u;

typedef struct f1ap_spatial_relation_for_resource_id_item_s {
  f1ap_reference_signal_u referenceSignal;
} f1ap_spatial_relation_for_resource_id_item_t;

typedef struct f1ap_spatial_relation_for_resource_id_s { // A_SEQUENCE_OF(struct F1AP_SpatialRelationforResourceIDItem) list;
  f1ap_spatial_relation_for_resource_id_item_t *f1ap_spatial_relation_for_resource_id_item;
  uint32_t f1ap_spatial_relation_for_resource_id_length;
} f1ap_spatial_relation_for_resource_id_t;

typedef struct f1ap_spatial_relation_info_s {
  f1ap_spatial_relation_for_resource_id_t spatialRelationforResourceID;
} f1ap_spatial_relation_info_t;

typedef union f1ap_pathloss_reference_signal_c {
  f1ap_ssb_t sSB;
  f1ap_dl_prs_t dL_PRS;
} f1ap_pathloss_reference_signal_u;

typedef struct f1ap_pathloss_reference_info_s {
  f1ap_pathloss_reference_signal_u pathlossReferenceSignal;
} f1ap_pathloss_reference_info_t;

typedef struct f1ap_srs_resource_set_item_s {
  uint8_t numSRSresourcesperset; // (O)
  f1ap_periodicity_list_t periodicityList; // (O)
  f1ap_spatial_relation_info_t spatialRelationInfo; // (O)
  f1ap_pathloss_reference_info_t pathlossReferenceInfo; // (O)
} f1ap_srs_resource_set_item_t;

typedef struct f1ap_srs_resource_set__list_s { // A_SEQUENCE_OF(struct F1AP_SRSResourceSetItem) list;
  f1ap_srs_resource_set_item_t *srs_resource_set_item;
  uint32_t srs_resource_set_list_length;
} f1ap_srs_resource_set__list_t;

typedef struct bit_string_s {
  uint8_t *buf; // BIT STRING body
  size_t size; // Size of the above buffer
  int bits_unused; // Unused trailing bits in the last octet (0..7)
} bit_string_t;

typedef union f1ap_ssb_positions_in_burst_c {
  bit_string_t shortBitmap;
  bit_string_t mediumBitmap;
  bit_string_t longBitmap;
} f1ap_ssb_positions_in_burst_u;

typedef struct f1ap_ssb_tf_configuration_s { // IE 9.3.1.203 (TS 38.473 V16.3.1)
  uint64_t sSB_frequency;
  uint8_t sSB_subcarrier_spacing; //    kHz15= 0, kHz30 = 1, kHz60      = 2, kHz120     = 3, kHz240     = 4
  int8_t sSB_Transmit_power;
  uint8_t sSB_periodicity; //    ms5= 0, ms10= 1, ms20= 2, ms40= 3, ms80= 4, ms160= 5
  uint8_t sSB_half_frame_offset;
  uint8_t sSB_SFN_offset;
  f1ap_ssb_positions_in_burst_u sSB_position_in_burst; /* OPTIONAL */
  bit_string_t sFNInitialisationTime; /* OPTIONAL */
} f1ap_ssb_tf_configuration_t;

typedef struct f1ap_ssb_information_item_s {
  f1ap_ssb_tf_configuration_t sSB_Configuration;
  uint16_t pCI_NR;
} f1ap_ssb_information_item_t;

typedef struct f1ap_ssb_information_list_s { // A_SEQUENCE_OF(struct F1AP_SSBInformationItem) list;
  f1ap_ssb_information_item_t *ssb_information_item;
  uint32_t ssb_information_list_length;
} f1ap_ssb_information_list_t;

typedef struct f1ap_ssb_information_s { // IE 9.3.1.202 (TS 38.473 V16.3.1)
  f1ap_ssb_information_list_t sSBInformationList;
} f1ap_ssb_information_t;

typedef struct f1ap_requested_SRS_transmission_characteristics_s {
  long numberOfTransmissions; // (O) no of periodic transmission, 0= infinite no of SRS transmission, Applicable only if
                              // Resource type IE is periodic
  uint8_t resourceType; // (M)
  f1ap_bandwidth_srs_t bandwidth_srs; // (M)
  f1ap_srs_resource_set__list_t sRSResourceSetList; // (O) A_SEQUENCE_OF(struct F1AP_SRSResourceSetItem) list;
  f1ap_ssb_information_t sSBInformation; // OPTIONAL

  // TODO optional
  /*  struct F1AP_SRSResourceSetList    *sRSResourceSetList;    // OPTIONAL
    struct F1AP_SSBInformation  *sSBInformation;        // OPTIONAL*/
} f1ap_requested_SRS_transmission_characteristics_t;

typedef struct f1ap_positioning_information_req_s {
  uint32_t gNB_CU_ue_id; // IE 9.3.1.4 (M)
  uint32_t gNB_DU_ue_id; // IE 9.3.1.5 (M)
  // nrppa_f1ap_info_t nrppa_msg_info; // TODO check if it is allowed info needed by DL nrppa info needed for UL nrppa
  f1ap_requested_SRS_transmission_characteristics_t req_SRS_info; // IE 9.3.1.175 (O)
} f1ap_positioning_information_req_t;

#endif /* F1AP_MESSAGES_TYPES_H_ */
