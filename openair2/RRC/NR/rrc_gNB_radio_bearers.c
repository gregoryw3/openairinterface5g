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

#include "rrc_gNB_radio_bearers.h"
#include <stddef.h>
#include "E1AP_RLC-Mode.h"
#include "RRC/NR/nr_rrc_defs.h"
#include "T.h"
#include "asn_internal.h"
#include "assertions.h"
#include "common/platform_constants.h"
#include "common/utils/T/T.h"
#include "ngap_messages_types.h"
#include "oai_asn1.h"
#include "openair2/LAYER2/nr_pdcp/nr_pdcp_asn1_utils.h"
#include "common/utils/alg/find.h"

static bool eq_qfi(const void *vval, const void *vit)
{
  const int id = *(const int *)vval;
  const nr_rrc_qos_t *elem = (const nr_rrc_qos_t *)vit;
  return elem->qos.qfi == id;
}

/** @brief Retrieves mapped QoS in UE context for the input @param qfi
 *  @return pointer to the found QoS, NULL if not found */
nr_rrc_qos_t *find_qos(seq_arr_t *seq, int qfi)
{
  DevAssert(seq);
  elm_arr_t elm = find_if(seq, &qfi, eq_qfi);
  if (elm.found)
    return (nr_rrc_qos_t *)elm.it;
  return NULL;
}

/** @brief Adds a new QoS @param in to UE context the list
 *  @note A UE can have up to 64 QoS flows which can be multiplexed
 *  into one or more DRBs. The QFI is the unique ID of the mapping.
 *  @return pointer to the newly added QoS */
nr_rrc_qos_t *add_qos(seq_arr_t *qos, const pdusession_level_qos_parameter_t *in)
{
  DevAssert(qos);
  DevAssert(in);

  if (seq_arr_size(qos) == MAX_QOS_FLOWS) {
    LOG_W(NR_RRC, "Reached maximum number of QoS flows = %ld\n", seq_arr_size(qos));
    return NULL;
  }

  nr_rrc_qos_t item = {.qos = *in};
  seq_arr_push_back(qos, &item, sizeof(nr_rrc_qos_t));

  // Double check successful add
  nr_rrc_qos_t *added = find_qos(qos, in->qfi);
  DevAssert(added);
  LOG_I(NR_RRC, "Added QoS flow with qfi=%d, total number of QoS flows = %ld\n", in->qfi, seq_arr_size(qos));

  // Only one QoS flow is supported
  AssertFatal(seq_arr_size(qos) == 1, "only 1 Qos flow supported\n");

  return added;
}

/** @brief Free QoS flows list items */
static void free_qos(void *ptr) { /*nothing to do*/ }

/** @brief Free QoS flows list */
static void free_rrc_qos_list(seq_arr_t *seq)
{
  seq_arr_free(seq, free_qos);
}

static bool eq_pdu_session_id(const void *vval, const void *vit)
{
  const int id = *(const int *)vval;
  const rrc_pdu_session_param_t *elem = vit;
  return elem->param.pdusession_id == id;
}

/** @brief Free pdusession_t */
void free_pdusession(void *ptr)
{
  rrc_pdu_session_param_t *elem = ptr;
  free_rrc_qos_list(&elem->param.qos);
  free_byte_array(elem->param.nas_pdu);
}

/** @brief Retrieves PDU Session for the input ID
 *  @return pointer to the found PDU Session, NULL if not found */
rrc_pdu_session_param_t *find_pduSession(seq_arr_t *seq, int id)
{
  DevAssert(seq);
  elm_arr_t elm = find_if(seq, &id, eq_pdu_session_id);
  if (elm.found)
    return (rrc_pdu_session_param_t *)elm.it;
  return NULL;
}

/** @brief Adds a new PDU Session to the list
 *  @return pointer to the new PDU Session */
rrc_pdu_session_param_t *add_pduSession(seq_arr_t *sessions_ptr, const pdusession_t *in)
{
  DevAssert(sessions_ptr);
  DevAssert(in);

  if (seq_arr_size(sessions_ptr) == NGAP_MAX_PDU_SESSION) {
    LOG_W(NR_RRC, "Reached maximum number of PDU Session = %ld\n", seq_arr_size(sessions_ptr));
    return NULL;
  }

  rrc_pdu_session_param_t *exists = find_pduSession(sessions_ptr, in->pdusession_id);
  if (exists) {
    LOG_E(NR_RRC, "Trying to add an already existing PDU Session with ID=%d\n", in->pdusession_id);
    return NULL;
  }

  rrc_pdu_session_param_t new = {.param = *in, .status = PDU_SESSION_STATUS_NEW, .xid = -1};
  seq_arr_push_back(sessions_ptr, &new, sizeof(rrc_pdu_session_param_t));
  rrc_pdu_session_param_t *added = find_pduSession(sessions_ptr, in->pdusession_id);
  DevAssert(added);
  LOG_I(NR_RRC, "Added PDU Session %d, (total nb of sessions = %ld)\n", in->pdusession_id, seq_arr_size(sessions_ptr));

  return added;
}

/** @brief Removes a PDU Session from the list by ID
 *  @return true if successfully removed, false if not found */
bool rm_pduSession(seq_arr_t *sessions, int pdusession_id)
{
  DevAssert(sessions);

  rrc_pdu_session_param_t *session = find_pduSession(sessions, pdusession_id);

  if (session) {
    LOG_I(NR_RRC, "Removing PDU Session %d from RRC setup list\n", pdusession_id);
    seq_arr_erase_deep(sessions, session, free_pdusession);
    return true;
  }

  LOG_W(NR_RRC, "pdusession_id=%d not found to remove\n", pdusession_id);
  return false;
}

/** @brief Add drb_t item in the UE context list for @param pdusession_id */
drb_t *nr_rrc_add_drb(seq_arr_t *drb_ptr, int pdusession_id, nr_pdcp_configuration_t *pdcp)
{
  DevAssert(drb_ptr);
  DevAssert(pdcp != NULL);
  DevAssert(pdusession_id > 0 && pdusession_id <= NGAP_MAX_PDU_SESSION);

  // Get next available DRB ID
  int drb_id = 0;

  // First, try to find the lowest available ID (prefer smaller IDs)
  for (drb_id = 1; drb_id <= MAX_DRBS_PER_UE; drb_id++) {
    if (get_drb(drb_ptr, drb_id) == NULL) {
      break; // Found available ID
    }
  }

  if (drb_id > MAX_DRBS_PER_UE) {
    LOG_E(NR_RRC, "Cannot set up new DRB for pdusession_id=%d - reached maximum capacity\n", pdusession_id);
    return NULL;
  }

  // Add item to the list
  drb_t in = {.drb_id = drb_id, .pdusession_id = pdusession_id, .pdcp_config = *pdcp};
  seq_arr_push_back(drb_ptr, &in, sizeof(drb_t));
  drb_t *out = get_drb(drb_ptr, drb_id);
  DevAssert(out);
  AssertFatal(seq_arr_size(drb_ptr) == 1, "only 1 DRB per PDU Session supported\n");
  return out;
}

static bool eq_drb_id(const void *vval, const void *vit)
{
  const int id = *(const int *)vval;
  const drb_t *elem = (const drb_t *)vit;
  return elem->drb_id == id;
}

/** @brief Retrieves DRB for the input ID
 *  @return pointer to the found DRB, NULL if not found */
drb_t *get_drb(seq_arr_t *seq, int id)
{
  DevAssert(id > 0 && id <= MAX_DRBS_PER_UE);
  elm_arr_t elm = find_if(seq, &id, eq_drb_id);
  if (elm.found)
    return (drb_t *)elm.it;
  return NULL;
}

/** @brief Free pdusession_t */
void free_drb(void *ptr)
{
  // do nothing
}

rrc_pdu_session_param_t *find_pduSession_from_drbId(gNB_RRC_UE_t *ue, int drb_id)
{
  const drb_t *drb = get_drb(&ue->drbs, drb_id);
  if (!drb) {
    LOG_E(NR_RRC, "UE %d: DRB %d not found\n", ue->rrc_ue_id, drb_id);
    return NULL;
  }
  int id = drb->pdusession_id;
  return find_pduSession(&ue->pduSessions, id);
}

static bool eq_drb_pdu_session_id(const void *vval, const void *vit)
{
  const int *id = (const int *)vval;
  const drb_t *elem = (const drb_t *)vit;
  return elem->pdusession_id == *id;
}

/** @brief Finds the first DRB with the given PDU session ID.
 *  @return Pointer to matching drb_t or NULL if not found. */
static drb_t *find_drb_by_pdusession_id(seq_arr_t *seq, int pdusession_id)
{
  DevAssert(seq);
  DevAssert(pdusession_id > 0 && pdusession_id <= NGAP_MAX_PDU_SESSION);
  elm_arr_t elm = find_if(seq, &pdusession_id, eq_drb_pdu_session_id);
  if (elm.found)
    return (drb_t *)elm.it;
  return NULL;
}

/** @brief Removes all DRBs associated with a given PDU session ID */
bool rm_drbs(seq_arr_t *drbs, int pdusession_id)
{
  DevAssert(drbs);
  DevAssert(pdusession_id > 0 && pdusession_id <= NGAP_MAX_PDU_SESSION);

  drb_t *drb = find_drb_by_pdusession_id(drbs, pdusession_id);
  if (!drb) {
    LOG_W(NR_RRC, "No DRBs found for pdusession_id=%d to remove\n", pdusession_id);
    return false;
  }

  do {
    LOG_I(NR_RRC, "Removing DRB ID %d associated with PDU Session ID %d\n", drb->drb_id, pdusession_id);
    seq_arr_erase_deep(drbs, drb, free_drb);
    drb = find_drb_by_pdusession_id(drbs, pdusession_id);
  } while (drb);

  return true;
}

bearer_context_pdcp_config_t set_bearer_context_pdcp_config(const nr_pdcp_configuration_t pdcp,
                                                            bool um_on_default_drb,
                                                            const nr_redcap_ue_cap_t *redcap_cap)
{
  bearer_context_pdcp_config_t out = {0};
  if (redcap_cap && redcap_cap->support_of_redcap_r17 && !redcap_cap->pdcp_drb_long_sn_redcap_r17) {
    LOG_I(NR_RRC, "UE is RedCap without long PDCP SN support: overriding PDCP SN size to 12\n");
    out.pDCP_SN_Size_DL = NR_PDCP_Config__drb__pdcp_SN_SizeDL_len12bits;
    out.pDCP_SN_Size_UL = NR_PDCP_Config__drb__pdcp_SN_SizeUL_len12bits;
  } else {
    out.pDCP_SN_Size_DL = encode_sn_size_dl(pdcp.drb.sn_size);
    out.pDCP_SN_Size_UL = encode_sn_size_ul(pdcp.drb.sn_size);
  }
  out.discardTimer = encode_discard_timer(pdcp.drb.discard_timer);
  out.reorderingTimer = encode_t_reordering(pdcp.drb.t_reordering);
  out.rLC_Mode = um_on_default_drb ? E1AP_RLC_Mode_rlc_um_bidirectional : E1AP_RLC_Mode_rlc_am;
  out.pDCP_Reestablishment = false;
  return out;
}

static nr_sdap_configuration_t get_sdap_config(const bool enable_sdap)
{
  nr_sdap_configuration_t sdap = {.header_dl_absent = !enable_sdap, .header_ul_absent = !enable_sdap};
  return sdap;
}

/** @brief Classify 5QI value by resource type per 3GPP TS 23.501 Table 5.7.4-1 */
typedef enum {
  QOS_RESOURCE_TYPE_DC_GBR, // 82-90 (Delay-critical GBR)
  QOS_RESOURCE_TYPE_GBR, // 1,2,3,4,65,66,67,71,72,73,74,75,76
  QOS_RESOURCE_TYPE_NON_GBR // 5,6,7,8,9,10,11,69,70,79,80
} qos_resource_type_t;

typedef struct {
  uint8_t five_qi;
  qos_resource_type_t type;
} five_qi_map_t;

static const five_qi_map_t five_qi_class_map[] = {
    // Delay-critical GBR
    {82, QOS_RESOURCE_TYPE_DC_GBR},
    {83, QOS_RESOURCE_TYPE_DC_GBR},
    {84, QOS_RESOURCE_TYPE_DC_GBR},
    {85, QOS_RESOURCE_TYPE_DC_GBR},
    {86, QOS_RESOURCE_TYPE_DC_GBR},
    {87, QOS_RESOURCE_TYPE_DC_GBR},
    {88, QOS_RESOURCE_TYPE_DC_GBR},
    {89, QOS_RESOURCE_TYPE_DC_GBR},
    {90, QOS_RESOURCE_TYPE_DC_GBR},

    // GBR
    {1, QOS_RESOURCE_TYPE_GBR},
    {2, QOS_RESOURCE_TYPE_GBR},
    {3, QOS_RESOURCE_TYPE_GBR},
    {4, QOS_RESOURCE_TYPE_GBR},
    {65, QOS_RESOURCE_TYPE_GBR},
    {66, QOS_RESOURCE_TYPE_GBR},
    {67, QOS_RESOURCE_TYPE_GBR},
    {71, QOS_RESOURCE_TYPE_GBR},
    {72, QOS_RESOURCE_TYPE_GBR},
    {73, QOS_RESOURCE_TYPE_GBR},
    {74, QOS_RESOURCE_TYPE_GBR},
    {75, QOS_RESOURCE_TYPE_GBR},
    {76, QOS_RESOURCE_TYPE_GBR},

    // Non-GBR
    {5, QOS_RESOURCE_TYPE_NON_GBR},
    {6, QOS_RESOURCE_TYPE_NON_GBR},
    {7, QOS_RESOURCE_TYPE_NON_GBR},
    {8, QOS_RESOURCE_TYPE_NON_GBR},
    {9, QOS_RESOURCE_TYPE_NON_GBR},
    {10, QOS_RESOURCE_TYPE_NON_GBR},
    {11, QOS_RESOURCE_TYPE_NON_GBR},
    {69, QOS_RESOURCE_TYPE_NON_GBR},
    {70, QOS_RESOURCE_TYPE_NON_GBR},
    {79, QOS_RESOURCE_TYPE_NON_GBR},
    {80, QOS_RESOURCE_TYPE_NON_GBR},
};

static qos_resource_type_t get_5qi_resource_type(uint8_t five_qi)
{
  for (size_t i = 0; i < sizeof(five_qi_class_map) / sizeof(five_qi_class_map[0]); ++i) {
    if (five_qi_class_map[i].five_qi == five_qi)
      return five_qi_class_map[i].type;
  }
  return QOS_RESOURCE_TYPE_NON_GBR; // default
}

// DRB multiplexing limits per resource type (3GPP TS 23.501 compliant)
#define MAX_QOS_FLOWS_PER_DRB_DC_GBR 1 // Strict isolation for delay-critical GBR
#define MAX_QOS_FLOWS_PER_DRB_GBR 2 // Conservative multiplexing for GBR
#define MAX_QOS_FLOWS_PER_DRB_NON_GBR 5 // More flexible multiplexing for Non-GBR

/** @brief Check if 5QI requires dedicated DRB based on QoS characteristics */
static bool requires_dedicated_drb(uint8_t five_qi)
{
  // high priority and low-PER services get dedicated DRBs
  // (e.g. mission-critical and live streaming flows)
  return (five_qi == 4 || five_qi == 6 || five_qi == 7 || five_qi == 8 || five_qi == 9 || five_qi == 10 || five_qi == 70
          || five_qi == 80 || (five_qi >= 71 && five_qi <= 73));
}

/** @brief Count QoS flows mapped to a specific DRB by resource type */
static void count_drb_qos_flows_by_type(const seq_arr_t *qos_flows,
                                        int drb_id,
                                        int *dc_gbr_count,
                                        int *gbr_count,
                                        int *non_gbr_count)
{
  *dc_gbr_count = *gbr_count = *non_gbr_count = 0;

  FOR_EACH_SEQ_ARR(nr_rrc_qos_t *, qos, qos_flows)
  {
    if (qos->drb_id == drb_id) {
      qos_resource_type_t type = get_5qi_resource_type(qos->qos.fiveQI);
      switch (type) {
        case QOS_RESOURCE_TYPE_DC_GBR:
          (*dc_gbr_count)++;
          break;
        case QOS_RESOURCE_TYPE_GBR:
          (*gbr_count)++;
          break;
        case QOS_RESOURCE_TYPE_NON_GBR:
          (*non_gbr_count)++;
          break;
      }
    }
  }
}

/** @brief Find existing DRB that can accept a QoS flow based on resource type and multiplexing limits */
static int find_suitable_drb_for_qos(gNB_RRC_UE_t *UE,
                                     int pdusession_id,
                                     const pdusession_level_qos_parameter_t *qos_params,
                                     const seq_arr_t *existing_qos_flows)
{
  qos_resource_type_t type = get_5qi_resource_type(qos_params->fiveQI);

  // Check if this 5QI requires a dedicated DRB - if so, no existing DRB can be reused
  if (requires_dedicated_drb(qos_params->fiveQI)) {
    return -1; // No existing DRB suitable for dedicated flows
  }

  // For non-dedicated flows, try to find existing DRB with available capacity
  FOR_EACH_SEQ_ARR(drb_t *, drb, &UE->drbs)
  {
    if (drb->pdusession_id != pdusession_id)
      continue;

    int dc_gbr_count, gbr_count, non_gbr_count;
    count_drb_qos_flows_by_type(existing_qos_flows, drb->drb_id, &dc_gbr_count, &gbr_count, &non_gbr_count);

     // Check if this DRB can accept more flows of this resource type
     bool has_capacity = false;
     switch (type) {
       case QOS_RESOURCE_TYPE_DC_GBR:
         has_capacity = (dc_gbr_count < MAX_QOS_FLOWS_PER_DRB_DC_GBR);
         break;
       case QOS_RESOURCE_TYPE_GBR:
         has_capacity = (gbr_count < MAX_QOS_FLOWS_PER_DRB_GBR);
         break;
       case QOS_RESOURCE_TYPE_NON_GBR:
         has_capacity = (non_gbr_count < MAX_QOS_FLOWS_PER_DRB_NON_GBR);
         break;
     }

     if (has_capacity) {
      LOG_I(NR_RRC,
            "Found suitable DRB %d for 5QI %ld (QFI %d) - current flows: DC-GBR=%d, GBR=%d, Non-GBR=%d\n",
            drb->drb_id,
            qos_params->fiveQI,
            qos_params->qfi,
            dc_gbr_count,
            gbr_count,
            non_gbr_count);
      return drb->drb_id;
    }
  }

  return -1; // No suitable existing DRB found
}

/** @brief Add PDU Sessions and DRBs to UE context list. For each QoS flow in the setup list, adds a DRB */
void nr_rrc_add_bearers(gNB_RRC_INST *rrc, gNB_RRC_UE_t *UE, int n, pdusession_t *sessions)
{
  for (int i = 0; i < n; i++) {
    // Retrieve SDAP configuration and PDU Session to the list
    sessions[i].sdap_config = get_sdap_config(rrc->configuration.enable_sdap);
    rrc_pdu_session_param_t *pduSession = add_pduSession(&UE->pduSessions, &sessions[i]);
    if (!pduSession) {
      LOG_E(NR_RRC, "Could not add PDU Session %d for UE %d\n", sessions[i].pdusession_id, UE->rrc_ue_id);
      continue;
    }
    pdusession_t *session = &pduSession->param;

    // QoS to DRB mapping
    DevAssert(seq_arr_size(&session->qos) == 1);
    // Intelligent QoS to DRB mapping based on 3GPP TS 23.501
    FOR_EACH_SEQ_ARR(nr_rrc_qos_t *, qos, &session->qos) {
      // First, try to find an existing suitable DRB
      int drb_id = find_suitable_drb_for_qos(UE, session->pdusession_id, &qos->qos, &session->qos);

      // If no suitable existing DRB found, create a new one
      if (drb_id == -1) {
        drb_t *rrc_drb = nr_rrc_add_drb(&UE->drbs, session->pdusession_id, &rrc->pdcp_config);
        if (!rrc_drb) {
          LOG_E(NR_RRC,
                "UE %d: failed to create DRB for PDU session ID %d, QFI %d\n",
                UE->rrc_ue_id,
                session->pdusession_id,
                qos->qos.qfi);
          continue;
        }
        drb_id = rrc_drb->drb_id;
        LOG_I(NR_RRC, "UE %d: created new DRB %d for QFI %d (5QI %ld)\n", UE->rrc_ue_id, drb_id, qos->qos.qfi, qos->qos.fiveQI);
      }

      // Assign the DRB ID to the QoS flow
      qos->drb_id = drb_id;

      /* Set default DRB to the first one added in current PDU Session */
      if (!sessions[i].sdap_config.default_drb)
        sessions[i].sdap_config.default_drb = drb_id;

      LOG_I(NR_RRC,
            "UE %d: assigned DRB %d to QFI %d (5QI %ld) in PDU session %d\n",
            UE->rrc_ue_id,
            drb_id,
            qos->qos.qfi,
            qos->qos.fiveQI,
            session->pdusession_id);
    }
  }
}
