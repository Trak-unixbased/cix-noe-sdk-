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

#ifndef BACKEND_ADAPTER_H
#define BACKEND_ADAPTER_H

#include "cix_noe_standard_api.h"
#include "cix_noe_b2.h"
#include <string>
#include <memory>

class BackendAdapter {
public:
    virtual ~BackendAdapter() = default;

    // Initialize and deinitialize context
    // These methods are used to create and destroy the context for the backend.
    // They should be called before any other operations on the backend.
    virtual noe_status_t init_context() = 0;
    virtual noe_status_t deinit_context() = 0;

    virtual noe_status_t config_global(const noe_context_t ctx, env_type_t types, void* config) = 0;

#ifdef __cplusplus
    virtual noe_status_t load_graph(const noe_context_t ctx, const char* graph_file, uint32_t graph_size,
        uint64_t* id, graph_config_t *config = nullptr) = 0;
#else
    virtual noe_status_t load_graph(const noe_context_t ctx, const char* graph_file, uint32_t graph_size,
        uint64_t* id, graph_config_t *config) = 0;
#endif
// #ifdef __cplusplus
//     virtual noe_status_t noe_load_graph_helper(const noe_context_t ctx, const char* graph_buf,
//         uint32_t graph_size, uint64_t* id, graph_config_t *config = nullptr) = 0;
// #else
//     virtual noe_status_t noe_load_graph_helper(const noe_context_t ctx, const char* graph_buf,
//         uint32_t graph_size, uint64_t* id, graph_config_t *config) = 0;
// #endif
    virtual noe_status_t unload_graph(const noe_context_t ctx, uint64_t id) = 0;
// #endif
    virtual noe_status_t job_infer_sync(const noe_context_t ctx, uint64_t job, int32_t time_out) = 0;
#ifdef __cplusplus
    virtual noe_status_t job_infer_async(const noe_context_t ctx, uint64_t job, job_callback_func_t cb_func=nullptr) = 0;
#else
    virtual noe_status_t job_infer_async(const noe_context_t ctx, uint64_t job, job_callback_func_t cb_func) = 0;
#endif
// #ifdef __cplusplus
//     virtual noe_status_t noe_job_infer_wait(const noe_context_t ctx, uint64_t job, job_status_t* status, job_callback_func_t* cb_func=nullptr, int32_t time_out = 0) = 0;
// #else
//     virtual noe_status_t noe_job_infer_wait(const noe_context_t ctx, uint64_t job, job_status_t* status, job_callback_func_t* cb_func, int32_t time_out) = 0;
// #endif
//     virtual noe_status_t noe_job_concel(const noe_context_t ctx, uint64_t job) = 0;
#ifdef __cplusplus
    virtual noe_status_t create_job(const noe_context_t ctx, uint64_t graph, uint64_t* job, job_config_t *config = nullptr) = 0;
#else
    virtual noe_status_t create_job(const noe_context_t ctx, uint64_t graph, uint64_t* job, job_config_t *config) = 0;
#endif
    virtual noe_status_t clean_job(const noe_context_t ctx, uint64_t job) = 0;
//     virtual noe_status_t noe_job_set_prior(const noe_context_t ctx, uint64_t job, job_prior_t p_type) = 0;
#ifdef __cplusplus
    virtual noe_status_t get_job_status(const noe_context_t ctx, uint64_t job, job_status_t* status, int32_t timeout = 0) = 0;
#else
    virtual noe_status_t get_job_status(const noe_context_t ctx, uint64_t job, job_status_t* status, int32_t timeout) = 0;
#endif
    virtual noe_status_t load_tensor(const noe_context_t ctx, uint64_t job, uint32_t tensor, const void* data) = 0;
    virtual noe_status_t get_tensor(const noe_context_t ctx, uint64_t job, tensor_type_t type, uint32_t tensor, void* data) = 0;
    virtual noe_status_t config_job(const noe_context_t ctx, uint64_t job, uint64_t types, void* config) = 0;
    virtual noe_status_t get_tensor_count(const noe_context_t ctx, uint64_t id, tensor_type_t type, uint32_t* cnt) = 0;
    virtual noe_status_t get_tensor_descriptor(const noe_context_t ctx, uint64_t id, tensor_type_t type, uint32_t index, tensor_desc_t* desc) = 0;
//     virtual noe_status_t noe_get_tensor_attr_by_name(const noe_context_t ctx, uint64_t* id, tensor_type_t type, const char* name, tensor_desc_t* desc) = 0;
//     virtual noe_status_t noe_set_input_tensor_data_by_index(const noe_context_t ctx, uint64_t job,
//         uint32_t index, void* data) = 0;
//     virtual noe_status_t noe_set_input_tensor_data_by_name(const noe_context_t ctx, uint64_t job,
//         const char* name, void* data) = 0;
//     virtual noe_status_t noe_get_tensor_data_by_index(const noe_context_t ctx, uint64_t job,
//         tensor_type_t type, uint32_t index, void* data) = 0;
//     virtual noe_status_t noe_get_tensor_data_by_name(const noe_context_t ctx, uint64_t job,
//         tensor_type_t type, const char* name, void* data) = 0;
//     virtual noe_status_t noe_finish_batch(const noe_context_t *ctx, uint64_t graph_id,
//         uint32_t queue_id, job_config_t *create_cfg) = 0;
//     virtual noe_status_t noe_get_job_info(const noe_context_t ctx, uint64_t job, job_info_t* info) = 0;
//     virtual noe_status_t noe_get_profiler(const noe_context_t ctx, uint64_t job, void* profiler_info) = 0;
//     virtual noe_status_t noe_save_log(const noe_context_t ctx, uint64_t job, char* log_buff, char* save_name) = 0;
#ifdef __cplusplus
    virtual noe_status_t ioctl(const noe_context_t ctx, device_type_t device_type, ioctl_cmd_t cmd, void *arg = nullptr) = 0;
#else
    virtual noe_status_t ioctl(const noe_context_t ctx, device_type_t device_type, ioctl_cmd_t cmd, void *arg) = 0;
#endif
//     virtual noe_status_t noe_set_log_level(const noe_context_t *ctx, int mode) = 0;
//     virtual noe_status_t noe_get_log_level(const noe_context_t *ctx, int* mode) = 0;
    // virtual noe_status_t set_freq(int idx) = 0;
    virtual noe_status_t get_partition_count(const noe_context_t ctx, uint32_t* cnt) = 0;
    virtual noe_status_t get_cluster_count(const noe_context_t ctx, uint32_t partition_id, uint32_t* cnt) = 0;
    virtual noe_status_t get_core_count(const noe_context_t ctx, uint32_t partition_id, uint32_t cluster, uint32_t* cnt) = 0;
    virtual noe_status_t get_target(const noe_context_t ctx, char *target) = 0;
    virtual noe_status_t get_device_status(const noe_context_t ctx, noe_device_status_t *status) = 0;
    virtual noe_status_t get_error_message(const noe_context_t ctx, noe_status_t status, const char** msg) = 0;

    virtual noe_status_t create_batch_queue(const noe_context_t ctx, uint64_t graph_id, uint32_t *queue_id) = 0;
    virtual noe_status_t clean_batch_queue(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id) = 0;
    virtual noe_status_t config_batch_dump(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id, uint64_t types, job_config_dump_t *dump_cfg) = 0;
    virtual noe_status_t add_batch(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id, char *inputs[], char *outputs[]) = 0;
    virtual noe_status_t finish_batch(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id, job_config_t *create_cfg) = 0;
    virtual noe_status_t specify_iobuf(const noe_context_t ctx, uint64_t job,shared_tensor_info_t *shared_buf) = 0;
    // virtual const char* get_last_error() = 0;

    virtual noe_status_t set_frequency(int frequency) {
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t enable_profiling(bool enable) {
        return NOE_STATUS_NOT_SUPPORTED;
    }

    /* ---- VSI / B2 backend extension methods (ported from b2 DPTSW-23254).
     * Default implementations return NOT_SUPPORTED so AipuAdapter need not
     * override them; VipliteAdapter overrides the ones it implements. ---- */

    virtual noe_status_t llm_set_input(const noe_context_t ctx, void* network, uint32_t index, void* buffer, uint32_t offset) {
        (void)ctx; (void)network; (void)index; (void)buffer; (void)offset;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t llm_set_output(const noe_context_t ctx, void* network, uint32_t index, void* buffer, uint32_t offset) {
        (void)ctx; (void)network; (void)index; (void)buffer; (void)offset;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t llm_create_task(const noe_context_t ctx, uint32_t count, void* llm_task) {
        (void)ctx; (void)count; (void)llm_task;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t llm_destroy_task(const noe_context_t ctx, void* llm_task) {
        (void)ctx; (void)llm_task;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t llm_add_network(const noe_context_t ctx, void* llm_task, void* network) {
        (void)ctx; (void)llm_task; (void)network;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t llm_query_task(const noe_context_t ctx, void* llm_task, noe_enum property, void* value) {
        (void)ctx; (void)llm_task; (void)property; (void)value;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t llm_set_task(const noe_context_t ctx, void* llm_task, noe_enum property, void* value) {
        (void)ctx; (void)llm_task; (void)property; (void)value;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t llm_run_task(const noe_context_t ctx, void* llm_task) {
        (void)ctx; (void)llm_task;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t llm_query_network(const noe_context_t ctx, void* network, noe_enum property, void* value) {
        (void)ctx; (void)network; (void)property; (void)value;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t create_buffer(const noe_context_t ctx, void* create_param, uint32_t size_of_param, void* buffer) {
        (void)ctx; (void)create_param; (void)size_of_param; (void)buffer;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t destroy_buffer(const noe_context_t ctx, void* buffer) {
        (void)ctx; (void)buffer;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual void* map_buffer(const noe_context_t ctx, void* buffer) {
        (void)ctx; (void)buffer;
        return nullptr;
    }
    virtual noe_status_t unmap_buffer(const noe_context_t ctx, void* buffer) {
        (void)ctx; (void)buffer;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t set_network(const noe_context_t ctx, void* network, noe_enum property, void* value) {
        (void)ctx; (void)network; (void)property; (void)value;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t query_network(const noe_context_t ctx, void* network, noe_enum property, void* value) {
        (void)ctx; (void)network; (void)property; (void)value;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t create_network(const noe_context_t ctx, void* param, uint32_t param_size, void* network) {
        (void)ctx; (void)param; (void)param_size; (void)network;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t query_hardware(const noe_context_t ctx, noe_enum property, uint32_t size, void* value) {
        (void)ctx; (void)property; (void)size; (void)value;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t query_input(const noe_context_t ctx, void* network, uint32_t index, noe_enum property, void* value) {
        (void)ctx; (void)network; (void)index; (void)property; (void)value;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t query_output(const noe_context_t ctx, void* network, uint32_t index, noe_enum property, void* value) {
        (void)ctx; (void)network; (void)index; (void)property; (void)value;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t prepare_network(const noe_context_t ctx, void* network) {
        (void)ctx; (void)network;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t destroy(const noe_context_t ctx) {
        (void)ctx;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t destroy_network(const noe_context_t ctx, void* network) {
        (void)ctx; (void)network;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t finish_network(const noe_context_t ctx, void* network) {
        (void)ctx; (void)network;
        return NOE_STATUS_NOT_SUPPORTED;
    }
    virtual noe_status_t flush_buffer(const noe_context_t ctx, void* buffer, noe_enum oper_type) {
        (void)ctx; (void)buffer; (void)oper_type;
        return NOE_STATUS_NOT_SUPPORTED;
    }
};

#endif // BACKEND_ADAPTER_H
