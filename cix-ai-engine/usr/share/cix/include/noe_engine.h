/* ---------------------------------------------------------------------
 Copyright 2026 Cix Technology Group Co., Ltd.  All rights reserved.
 SPDX-License-Identifier: Apache-2.0
 ---------------------------------------------------------------------*/
#ifndef NOE_ENGINE_H
#define NOE_ENGINE_H

#include <vector>
#include <string>
#include <cstdint>
#include "cix_noe_standard_api.h"

enum np_dtype_t {
    NP_INT8,
    NP_UINT8,
    NP_INT16,
    NP_UINT16,
    NP_INT32,
    NP_UINT32,
    NP_FLOAT16,
    NP_FLOAT32
};

struct MatrixData {
    void* data;
    int rows;
    int cols;
    int channels;
    np_dtype_t dtype;
    size_t data_size;

    MatrixData() : data(nullptr), rows(0), cols(0), channels(1), dtype(NP_FLOAT32), data_size(0) {}

    void release() {
        if (data != nullptr) {
            delete[] static_cast<char*>(data);
            data = nullptr;
        }
    }

    ~MatrixData() {
        release();
    }

    MatrixData(const MatrixData&) = delete;
    MatrixData& operator=(const MatrixData&) = delete;

    MatrixData(MatrixData&& other) noexcept
        : data(other.data), rows(other.rows), cols(other.cols),
          channels(other.channels), dtype(other.dtype), data_size(other.data_size) {
        other.data = nullptr;
    }

    MatrixData& operator=(MatrixData&& other) noexcept {
        if (this != &other) {
            release();
            data = other.data;
            rows = other.rows;
            cols = other.cols;
            channels = other.channels;
            dtype = other.dtype;
            data_size = other.data_size;
            other.data = nullptr;
        }
        return *this;
    }
};

class NoeEngine {
private:
    noe_context_t context_ = nullptr;
    uint64_t graph_id_ = 0;
    uint64_t job_id_ = 0;
    noe_device_t device_ = NOE_DEVICE_AIPU;
    std::string model_path_;
    job_config_npu_t npu_config;
    job_config_t create_job_cfg = {0};
    std::vector<np_dtype_t> input_type_;
    std::vector<float> input_dtype_min_;
    std::vector<float> input_dtype_max_;
    std::vector<tensor_desc_t> in_tensor_desc_;
    std::vector<np_dtype_t> output_type_;
    std::vector<float> output_dtype_min_;
    std::vector<float> output_dtype_max_;
    std::vector<tensor_desc_t> out_tensor_desc_;

    double dur_time_ = 0.0;
    double acc_time_ = 0.0;
    uint64_t cnt_time_ = 0;
    std::vector<double> dur_time_list_;
    double start_time_ = 0.0;
    double throughput_dur_time_ = 0.0;
    std::vector<double> thp_list_;

public:
    NoeEngine(const std::string& model_path, noe_device_t device=NOE_DEVICE_AIPU);
    ~NoeEngine();

    std::vector<MatrixData> forward(const std::vector<MatrixData>& input_mats, bool dequant_output=true);
    std::vector<MatrixData> forward(const MatrixData& input_mat, bool dequant_output=true);

    void clean();

    double get_cur_dur() const { return dur_time_; }
    double get_cur_fps() const { return dur_time_ > 0.0 ? 1.0 / dur_time_ : 0.0; }
    double fps_info() const { return acc_time_ > 0.0 ? static_cast<double>(cnt_time_) / acc_time_ : 0.0; }
    double get_ave_fps(uint32_t batch_size = 1) const;
    double get_max_fps(uint32_t batch_size = 1) const;
    void time_start();
    void time_dur();
    double get_thp(uint32_t batch_size = 1);
    double get_max_thp() const;
    double get_ave_thp() const;

    /** For benchmark: get input tensor count */
    uint32_t get_input_count() const { return static_cast<uint32_t>(in_tensor_desc_.size()); }
    /** For benchmark: get input tensor size in bytes */
    size_t get_input_tensor_size(uint32_t index) const;
    /** For benchmark: get input tensor dtype */
    np_dtype_t get_input_dtype(uint32_t index) const;
    /** For benchmark: get output tensor count */
    uint32_t get_output_count() const { return static_cast<uint32_t>(out_tensor_desc_.size()); }
    /** For benchmark: get output tensor size in bytes */
    size_t get_output_tensor_size(uint32_t index) const;
    /** For benchmark: get output tensor dtype */
    np_dtype_t get_output_dtype(uint32_t index) const;

private:
    void _init_context(noe_device_t device);
    void _load_graph();
    void _create_job();
    void _setup_tensors(tensor_type_t tensor_type);
    uint32_t _get_tensor_count(tensor_type_t tensor_type);
    void _setup_dtype_info(noe_data_type_t dtype, np_dtype_t& type, float& min_val, float& max_val);

    MatrixData preprocess_input(const MatrixData& input, size_t index);
    MatrixData bytes_to_mat(char* bytes, const tensor_desc_t& desc, np_dtype_t dtype);
    MatrixData deprocess_output(const MatrixData& output, size_t index);

    void mat_to_float_data(const MatrixData& input, std::vector<float>& float_data) const;
    void quantize_input_values(std::vector<float>& float_data, const tensor_desc_t& desc,
                               float dtype_min, float dtype_max) const;
    void dequantize_values(std::vector<float>& float_data, const tensor_desc_t& desc) const;
    MatrixData float_data_to_mat(const std::vector<float>& float_data, const MatrixData& shape_ref,
                                 np_dtype_t target_dtype) const;

    std::vector<MatrixData> _run_inference(bool dequant_output);
    void _record_infer_time(double infer_dur);

    static size_t get_dtype_size(np_dtype_t dtype);
    static double now_seconds();

    MatrixData clone_matrix(const MatrixData& src);
};

float half_to_float(uint16_t h);
uint16_t float_to_half(float f);

#endif // NOE_ENGINE_H
