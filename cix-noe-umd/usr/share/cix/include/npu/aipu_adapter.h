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

#ifndef AIPU_ADAPTER_H
#define AIPU_ADAPTER_H

#include "backend_adapter.h"
#include "noe_logging.h"

class AipuAdapter : public BackendAdapter {
public:
    AipuAdapter();
    ~AipuAdapter() override;

    noe_status_t init_context() override;
    noe_status_t deinit_context() override;

    // noe_status_t noe_init_context(noe_device_t device, noe_context_t* context) override;
    // noe_status_t noe_deinit_context(noe_context_t context) override;
    noe_status_t config_global(const noe_context_t ctx, env_type_t types, void* config) override;

    noe_status_t load_graph(const noe_context_t ctx, const char* graph_file, uint32_t graph_size, noe_graph_id_t* graph_id, graph_config_t *config) override;
    noe_status_t unload_graph(const noe_context_t ctx, uint64_t graph_id) override;

    noe_status_t get_tensor_count(const noe_context_t ctx, uint64_t id, tensor_type_t type, uint32_t* cnt) override;

    noe_status_t get_tensor_descriptor(const noe_context_t ctx, uint64_t id, tensor_type_t type, uint32_t index, tensor_desc_t* desc) override;
#ifdef __cplusplus
    noe_status_t create_job(const noe_context_t ctx, uint64_t graph,uint64_t* job, job_config_t *config = nullptr) override;
#else
    noe_status_t create_job(const noe_context_t ctx, uint64_t graph,uint64_t* job, job_config_t *config) override;
#endif
    noe_status_t config_job(const noe_context_t ctx, uint64_t job, uint64_t types, void* config) override;
    noe_status_t job_infer_sync(const noe_context_t ctx, uint64_t job, int32_t time_out) override;
#ifdef __cplusplus
    noe_status_t job_infer_async(const noe_context_t ctx, uint64_t job, job_callback_func_t cb_func=nullptr) override;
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

    noe_status_t get_device_status(const noe_context_t ctx, noe_device_status_t *status) override;
    noe_status_t get_target(const noe_context_t ctx, char *target) override;

    noe_status_t get_partition_count(const noe_context_t ctx, uint32_t* cnt) override;
    noe_status_t get_cluster_count(const noe_context_t ctx, uint32_t partition_id, uint32_t* cnt) override;
    noe_status_t get_core_count(const noe_context_t ctx, uint32_t partition_id, uint32_t cluster, uint32_t* cnt) override;

#ifdef __cplusplus
    noe_status_t ioctl(const noe_context_t ctx, device_type_t device_type, ioctl_cmd_t cmd, void *arg = nullptr) override;
#else
    noe_status_t ioctl(const noe_context_t ctx, device_type_t device_type, ioctl_cmd_t cmd, void *arg) override;
#endif

    noe_status_t create_batch_queue(const noe_context_t ctx, uint64_t graph_id, uint32_t *queue_id) override;
    noe_status_t clean_batch_queue(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id) override;
    noe_status_t config_batch_dump(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id, uint64_t types, job_config_dump_t *dump_cfg) override;
    noe_status_t add_batch(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id, char *inputs[], char *outputs[]) override;
    noe_status_t finish_batch(const noe_context_t ctx, uint64_t graph_id, uint32_t queue_id, job_config_t *create_cfg) override;
    noe_status_t specify_iobuf(const noe_context_t ctx, uint64_t job, shared_tensor_info_t *shared_buf) override;

    // noe_status_t run_job(noe_job_id_t job_id, void** inputs, size_t input_count) override;
    // noe_status_t get_output(noe_job_id_t job_id, size_t output_index,
    //                        void* output_data, size_t output_size) override;
    // noe_status_t destroy_job(noe_job_id_t job_id) override;

    // const char* get_last_error() override;
    // noe_status_t set_frequency(int frequency) override;
    // noe_status_t enable_profiling(bool enable) override;

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};

#endif // AIPU_ADAPTER_H