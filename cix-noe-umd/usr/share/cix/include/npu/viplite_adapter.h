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
 * VSI VIP Lite backend adapter: dlopens libNBGlinker.so and maps NOE API to vip_*.
 */

#ifndef VIPLITE_ADAPTER_H
#define VIPLITE_ADAPTER_H

#include "backend_adapter.h"
#include "noe_logging.h"
#include "../libs/libb2/include/nbg_linker/vip_lite.h"
#include "../libs/libb2/include/vip_lite_common.h"
#include "../libs/libb2/include/nbg_linker/vip_lite_llm.h"

class VipliteAdapter : public BackendAdapter {
public:
    VipliteAdapter();
    ~VipliteAdapter() override;

    noe_status_t init_context() override;
    noe_status_t deinit_context() override;

    noe_status_t config_global(const noe_context_t ctx, env_type_t types, void* config) override;

    noe_status_t load_graph(const noe_context_t ctx, const char* graph_file, uint32_t graph_size,
        noe_graph_id_t* graph_id, graph_config_t* config) override;
    noe_status_t unload_graph(const noe_context_t ctx, uint64_t graph_id) override;

    noe_status_t get_tensor_count(const noe_context_t ctx, uint64_t id, tensor_type_t type, uint32_t* cnt) override;
    noe_status_t get_tensor_descriptor(const noe_context_t ctx, uint64_t id, tensor_type_t type,
        uint32_t index, tensor_desc_t* desc) override;

#ifdef __cplusplus
    noe_status_t create_job(const noe_context_t ctx, uint64_t graph, uint64_t* job, job_config_t* config = nullptr) override;
#else
    noe_status_t create_job(const noe_context_t ctx, uint64_t graph, uint64_t* job, job_config_t* config) override;
#endif
    noe_status_t config_job(const noe_context_t ctx, uint64_t job, uint64_t types, void* config) override;
    noe_status_t job_infer_sync(const noe_context_t ctx, uint64_t job, int32_t time_out) override;
#ifdef __cplusplus
    noe_status_t job_infer_async(const noe_context_t ctx, uint64_t job, job_callback_func_t cb_func = nullptr) override;
#else
    noe_status_t job_infer_async(const noe_context_t ctx, uint64_t job, job_callback_func_t cb_func) override;
#endif

    noe_status_t clean_job(const noe_context_t ctx, uint64_t job) override;

#ifdef __cplusplus
    noe_status_t get_job_status(const noe_context_t ctx, uint64_t job, job_status_t* status, int32_t timeout = 0) override;
#else
    noe_status_t get_job_status(const noe_context_t ctx, uint64_t job, job_status_t* status, int32_t timeout) override;
#endif

    noe_status_t get_error_message(const noe_context_t ctx, noe_status_t status, const char** msg) override;

    noe_status_t load_tensor(const noe_context_t ctx, uint64_t job, uint32_t tensor, const void* data) override;
    noe_status_t get_tensor(const noe_context_t ctx, uint64_t job, tensor_type_t type, uint32_t tensor, void* data) override;

    noe_status_t get_device_status(const noe_context_t ctx, noe_device_status_t* status) override;
    noe_status_t get_target(const noe_context_t ctx, char* target) override;

    noe_status_t get_partition_count(const noe_context_t ctx, uint32_t* cnt) override;
    noe_status_t get_cluster_count(const noe_context_t ctx, uint32_t partition_id, uint32_t* cnt) override;
    noe_status_t get_core_count(const noe_context_t ctx, uint32_t partition_id, uint32_t cluster, uint32_t* cnt) override;

#ifdef __cplusplus
    noe_status_t ioctl(const noe_context_t ctx, device_type_t device_type, ioctl_cmd_t cmd, void* arg = nullptr) override;
#else
    noe_status_t ioctl(const noe_context_t ctx, device_type_t device_type, ioctl_cmd_t cmd, void* arg) override;
#endif

    noe_status_t create_batch_queue(const noe_context_t ctx, uint64_t graph_id, uint32_t* queue_id) override;
    noe_status_t clean_batch_queue(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id) override;
    noe_status_t config_batch_dump(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id,
        uint64_t types, job_config_dump_t* dump_cfg) override;
    noe_status_t add_batch(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id,
        char* inputs[], char* outputs[]) override;
    noe_status_t finish_batch(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id,
        job_config_t* create_cfg) override;
    noe_status_t specify_iobuf(const noe_context_t ctx, uint64_t job, shared_tensor_info_t* shared_buf) override;
    noe_status_t llm_set_input(const noe_context_t ctx, void* network, uint32_t index, void* buffer, uint32_t offset) override;
    noe_status_t llm_set_output(const noe_context_t ctx, void* network, uint32_t index, void* buffer, uint32_t offset) override;
    noe_status_t llm_create_task(const noe_context_t ctx, uint32_t count, void* llm_task) override;
    noe_status_t llm_destroy_task(const noe_context_t ctx, void* llm_task) override;
    noe_status_t llm_add_network(const noe_context_t ctx, void* llm_task, void* network) override;
    noe_status_t llm_query_task(const noe_context_t ctx, void* llm_task, noe_enum property, void* value) override;
    noe_status_t llm_set_task(const noe_context_t ctx, void* llm_task, noe_enum property, void* value) override;
    noe_status_t llm_run_task(const noe_context_t ctx, void* llm_task) override;
    noe_status_t llm_query_network(const noe_context_t ctx, void* network, noe_enum property, void* value) override;
    noe_status_t create_buffer(const noe_context_t ctx, void* create_param, uint32_t size_of_param, void* buffer) override;
    noe_status_t destroy_buffer(const noe_context_t ctx, void* buffer) override;
    void* map_buffer(const noe_context_t ctx, void* buffer) override;
    noe_status_t unmap_buffer(const noe_context_t ctx, void* buffer) override;
    noe_status_t set_network(const noe_context_t ctx, void* network, noe_enum property, void* value) override;
    noe_status_t query_network(const noe_context_t ctx, void* network, noe_enum property, void* value) override;
    noe_status_t create_network(const noe_context_t ctx, void* param, uint32_t param_size, void* network) override;
    noe_status_t query_hardware(const noe_context_t ctx, noe_enum property, uint32_t size, void* value) override;
    noe_status_t query_input(const noe_context_t ctx, void* network, uint32_t index, noe_enum property, void* value) override;
    noe_status_t query_output(const noe_context_t ctx, void* network, uint32_t index, noe_enum property, void* value) override;
    noe_status_t prepare_network(const noe_context_t ctx, void* network) override;
    noe_status_t destroy(const noe_context_t ctx) override;
    noe_status_t destroy_network(const noe_context_t ctx, void* network) override;
    noe_status_t finish_network(const noe_context_t ctx, void* network) override;
    noe_status_t flush_buffer(const noe_context_t ctx, void* buffer, noe_enum oper_type) override;

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
    void get_buffer_param(vip_network net, uint32_t index, bool is_input, vip_buffer_param_t* param);
    vip_status_e create_tensor_buffer(vip_buffer_create_params_t* param, vip_buffer* buf);
};

#endif /* VIPLITE_ADAPTER_H */
