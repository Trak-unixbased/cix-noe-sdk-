/* Copyright 2025 Cix Technology Group Co., Ltd.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef _CIX_NOE_LLM_H_
#define _CIX_NOE_LLM_H_

#include "cix_noe_common.h"
#include "cix_noe_b2.h"

/* Types follow order of vip_lite_llm.h; naming: vip -> noe, VIP -> NOE */

#ifdef __cplusplus
extern "C" {
#endif

typedef void* noe_llm_task;

/* \brief The list of properties of a llm_task.
  * \ingroup llm_task
 */
typedef enum _noe_llm_task_property_e {
    /* query llm_task */
    /*!< \brief The llm_task profling data, the returned value is noe_inference_profile_t */
    NOE_LLM_TASK_PROP_PROFILING = 0,

    /* set llm_task for NOELLM */
    NOE_LLM_TASK_PROP_SEQUENCE_LENGTH = 128,
    NOE_LLM_TASK_PROP_INPUT_OFFSET = 129,
} noe_llm_task_property_e;

/* \brief The list of properties of a noe_network added into llm_task.
  * \ingroup llm_task
 */
typedef enum _noe_llm_network_property_e {
    /* query noe_network added into llm_task */
    /*!< \brief The pointer of the query coef and coef size, the returned value is _noe_llm_lm_head_coeff_info*/
    NOE_LLM_NETWORK_PROP_LM_HEAD_COEF_INFO = 0,
    /*!< \brief The lm head decompress info, the returned value is _noe_llm_coeff_decompress_info*/
    NOE_LLM_NETWORK_PROP_COEFF_DECOMPRESS_INFO = 1,
} noe_llm_network_property_e;

/*! \brief the coef ptr and coef size
*/
typedef struct _noe_llm_lm_head_coeff_info {
    uint8_t* coef_ptr;
    noe_size_t coef_size;
} noe_llm_lm_head_coeff_info_t;

/*! \brief the kernel info saved in cmd
*/
typedef struct _noe_llm_coeff_decompress_info {
    /* the KernelZSize of the kernel*/
    uint32_t kernel_z_size;
    /* the kpc of the kernel */
    uint32_t kernel_per_core;
    uint32_t nn_core_count;
    uint32_t vz_group_bits;
    uint32_t dp_number;
} noe_llm_coeff_decompress_info_t;

/*
 * API declarations follow order of vip_lite_llm.h; naming: vip -> noe, VIP -> NOE.
 * Include this header after noe_status_t and noe_context_t are defined (e.g. from cix_noe_standard_api.h).
 */

/*
@brief set input buffer for network or change network input buffer.
@param ctx     Context from noe_init_context
@param network Opaque network handle
@param index  The index of network inputs.
@param buffer The input buffer of network.
@param offset The offset on input based on origin buffer.
       for llm, app could allocate a large buffer, and use the part of buffer as input or output.
       such as kv output come from kv cache.
*/
noe_status_t noe_llm_set_input(const noe_context_t ctx, void* network, uint32_t index, void* buffer, uint32_t offset);

/*
@brief set output buffer for network or change network output buffer.
@param ctx     Context from noe_init_context
@param network Opaque network handle
@param index  The index of network outputs.
@param buffer The output buffer of network.
@param offset The offset on output based on origin buffer.
       for llm, app could allocate a large buffer, and use the part of buffer as output or output.
       such as kv output come from kv cache.
*/
noe_status_t noe_llm_set_output(const noe_context_t ctx, void* network, uint32_t index, void* buffer, uint32_t offset);

/*
@brief Create a noe_llm_task object to run multiple tasks(network) and
       without interrupt between each network.
@param ctx      Context from noe_init_context
@param count   The maximum number of tasks supports by this llm task.
@param llm_task Return noe_llm_task object be created.
*/
noe_status_t noe_llm_create_task(const noe_context_t ctx, uint32_t count, void* llm_task);

/*
@brief Destroy llm task object which created by noe_llm_create_task.
@param ctx      Context from noe_init_context
@param llm_task noe_llm_task object.
*/
noe_status_t noe_llm_destroy_task(const noe_context_t ctx, void* llm_task);

/*
@brief add a noe_network object into llm_task.
@param ctx      Context from noe_init_context
@param llm_task object, network be added into llm_task.
@param network noe_network added into llm_task.
*/
noe_status_t noe_llm_add_network(const noe_context_t ctx, void* llm_task, void* network);

/*
@brief query task information.
@param ctx      Context from noe_init_context
@param llm_task noe_llm_task object
@param property Property enum to query (e.g. noe_llm_task_property_e)
@param value    Pointer to receive the property value
*/
noe_status_t noe_llm_query_task(const noe_context_t ctx, void* llm_task, noe_enum property, void* value);

/*
@brief set task information.
@param ctx      Context from noe_init_context
@param llm_task noe_llm_task object
@param property Property enum to set (e.g. noe_llm_task_property_e)
@param value    Pointer to input property value
*/
noe_status_t noe_llm_set_task(const noe_context_t ctx, void* llm_task, noe_enum property, void* value);

/*
@brief run tasks in llm task. only issue a interrupt after tasks complete.
@param ctx      Context from noe_init_context
@param llm_task noe_llm_task object
*/
noe_status_t noe_llm_run_task(const noe_context_t ctx, void* llm_task);

/*
@brief Query a property of the network object.
@param ctx      Context from noe_init_context
@param network  noe_network added into llm_task.
@param property A property noe_llm_network_property_e to be queried.
@param value    A pointer to memory to store the return value.
*/
noe_status_t noe_llm_query_network(const noe_context_t ctx, void* network, noe_enum property, void* value);

#ifdef __cplusplus
}
#endif

#endif // _CIX_NOE_LLM_H_
