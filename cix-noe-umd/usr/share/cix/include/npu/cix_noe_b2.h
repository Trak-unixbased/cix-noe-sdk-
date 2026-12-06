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

#ifndef _CIX_NOE_B2_H_
#define _CIX_NOE_B2_H_

#include <stdint.h>
#include "cix_noe_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Primitives used by types below (vip_lite_common style) */
typedef int32_t noe_enum;
typedef unsigned long long noe_address_t;
typedef uint64_t noe_size_t;

/* ========== Section from vip_lite_common.h (same order) ========== */

/* !\brief The memory type of from physical create noe_buffer.
  * \ingroup group_buffer
  * \version 2.2
 */
typedef enum _noe_buffer_from_phy_type_e {
    /*!< \brief None operation. invalid type */
    NOE_BUFFER_FROM_PHY_TYPE_NONE        = 0,
    /*! \brief Create a NOE buffer from the Host (physical). */
    NOE_BUFFER_FROM_PHY_TYPE_HOST        = 0x01,
    /*! \brief Create a NOE buffer from the Device(NPU) (physical). */
    NOE_BUFFER_FROM_PHY_TYPE_DEVICE      = 0x02,
} noe_buffer_from_phy_type_e;

/* !\brief The memory type of from user memory create noe_buffer.
  * \ingroup group_buffer
  * \version 2.2
 */
typedef enum _noe_buffer_from_user_mem_type_e {
    /*!< \brief None operation. invalid type */
    NOE_BUFFER_FROM_USER_MEM_TYPE_NONE    = 0,
    /*! \brief Create a NOE buffer from the Host (logical). */
    NOE_BUFFER_FROM_USER_MEM_TYPE_HOST    = 0x01,
} noe_buffer_from_user_mem_type_e;

/* !\brief The memory type of from user fd(file descriptor) create noe_buffer.
  * \ingroup group_buffer
  * \version 2.2
 */
typedef enum _noe_buffer_from_fd_type_e {
    /*!< \brief None operation. invalid type */
    NOE_BUFFER_FROM_FD_TYPE_NONE        = 0,
    /*! \brief Create a NOE buffer from DMA_BUF of Linux */
    NOE_BUFFER_FROM_FD_TYPE_DMA_BUF     = 0x01,
} noe_buffer_from_fd_type_e;

/* !\brief The data format list for buffer
 * \ingroup group_buffer
 * \version 2.0
 */
typedef enum _noe_buffer_format_e {
    /*! \brief A float type of buffer data */
    NOE_BUFFER_FORMAT_FP32 = 0,
    /*! \brief A half float type of buffer data */
    NOE_BUFFER_FORMAT_FP16 = 1,
    /*! \brief A 8 bit unsigned integer type of buffer data */
    NOE_BUFFER_FORMAT_UINT8 = 2,
    /*! \brief A 8 bit signed integer type of buffer data */
    NOE_BUFFER_FORMAT_INT8 = 3,
    /*! \brief A 16 bit unsigned integer type of buffer data */
    NOE_BUFFER_FORMAT_UINT16 = 4,
    /*! \brief A 16 signed integer type of buffer data */
    NOE_BUFFER_FORMAT_INT16 = 5,
    /*! \brief A char type of data */
    NOE_BUFFER_FORMAT_CHAR = 6,
    /*! \brief A bfloat 16 type of data */
    NOE_BUFFER_FORMAT_BFP16 = 7,
    /*! \brief A 32 bit integer type of data */
    NOE_BUFFER_FORMAT_INT32 = 8,
    /*! \brief A 32 bit unsigned signed integer type of buffer */
    NOE_BUFFER_FORMAT_UINT32 = 9,
    /*! \brief A 64 bit signed integer type of data */
    NOE_BUFFER_FORMAT_INT64 = 10,
    /*! \brief A 64 bit unsigned integer type of data */
    NOE_BUFFER_FORMAT_UINT64 = 11,
    /*! \brief A 64 bit float type of buffer data */
    NOE_BUFFER_FORMAT_FP64 = 12,
    /*! \brief A signed 4bits tensor */
    NOE_BUFFER_FORMAT_INT4 = 13,
    /*! \brief A unsigned 4bits tensor */
    NOE_BUFFER_FORMAT_UINT4 = 14,
    /*! \brief A bool 8 bit tensor */
    NOE_BUFFER_FORMAT_BOOL8 = 16,
} noe_buffer_format_e;

/* !\brief The quantization format list for buffer data
  * \ingroup group_buffer
  * \version 1.0
 */
typedef enum _noe_buffer_quantize_format_e {
    /*! \brief Not quantized format */
    NOE_BUFFER_QUANTIZE_NONE = 0,
    /*! \brief A quantization data type which specifies
               the fixed point position for whole tensor.*/
    NOE_BUFFER_QUANTIZE_DYNAMIC_FIXED_POINT = 1,
    /*! \brief A quantization data type which has scale value and
               zero point to match with TF and Android NN API for whole tensor. */
    NOE_BUFFER_QUANTIZE_TF_ASYMM = 2,
    /*! \brief A max value support quantize format */
    NOE_BUFFER_QUANTIZE_MAX,
} noe_buffer_quantize_format_e;

/* ========== Section from vip_lite.h (same order, only types that have noe counterpart) ========== */

/* \brief query hardware caps property
  * \ingroup group_global
 */
typedef enum _noe_query_hardware_property_e {
    /*!< \brief the customer ID of this NOE/NPU, the returned value is noe_uint32_t */
    NOE_QUERY_HW_PROP_CID = 0,
    /*!< \brief the number of deivce, the returned value is noe_uint32_t */
    NOE_QUERY_HW_PROP_DEVICE_COUNT = 1,
    /*!< \brief the number of core count for each device, the returned value is
        noe_uint32_t * device_count */
    NOE_QUERY_HW_PROP_CORE_COUNT_EACH_DEVICE = 2,
    NOE_QUERY_HW_PROP_MAX,
} noe_query_hardware_property_e;

/* \brief The list of properties of a network.
  * \ingroup group_network
  * \version 1.0
 */
typedef enum _noe_network_property_e {
    /* query network */
    /*!< \brief The number of layers in this network, the returned value is noe_uint32_t */
    NOE_NETWORK_PROP_LAYER_COUNT = 0,
    /*!< \brief The number of input in this network, the returned value is noe_uint32_t*/
    NOE_NETWORK_PROP_INPUT_COUNT = 1,
    /*!< \brief The number of output in this network, the returned value is noe_uint32_t*/
    NOE_NETWORK_PROP_OUTPUT_COUNT = 2,
    /*!< \brief The network name, the returned value is noe_char_t[64] */
    NOE_NETWORK_PROP_NETWORK_NAME = 3,

    /*!< \brief The size of memory pool, the returned value is noe_size_t*/
    NOE_NETWORK_PROP_MEMORY_POOL_SIZE = 6,
    /*!< \brief The network profling data, the returned value is noe_inference_profile_t */
    NOE_NETWORK_PROP_PROFILING = 7,
    /*!< \brief The the number of core for this network, the returned value is noe_uint8_t */
    NOE_NETWORK_PROP_CORE_COUNT = 8,
    /*!< \brief get the information of output of dumped layer. the returned value is noe_nld_output_t */
    NOE_NETWORK_PROP_GET_LAYER_DUMP_OUTPUT = 9,
    /*!< \brief Get the size of executable NBG, the returned value is noe_size_t */
    NOE_NETWORK_PROP_EXE_NBG_SIZE = 10,
    /*!< \brief Fill the executable NBG content in void* memory which specify by application,
        the returned value is NBG file in void* memory */
    NOE_NETWORK_PROP_EXE_NBG_GENERATE = 11,
    /*!< \brief The state of this network, the returned value is noe_network_state_e */
    NOE_NETWORK_PROP_STATE = 12,
    /*!< \brief The size of kinds of video memory size, the returned value is noe_video_memory_info_t */
    NOE_NETWORK_PROP_VIDEO_MEMORY_SIZE = 13,

    /* set network */
    /* set network property should be called before noe_prepare_network */
    /*!< \brief set network to enable change PPU parameters feature for this noe_network.
       the noe_set_network value param used to indicates disable or enable this feature.
       noe_uint8_t *value is 0x1, enable change ppu param for the input of network.
       noe_uint8_t *value is 0x2, enable change ppu param for the output of network.
       noe_uint8_t *value is 0x3, enable change ppu param for both inupt and output of network.
       noe_uint8_t *value is 0, disable change ppu param
       The value is noe_uint8_t */
    NOE_NETWORK_PROP_CHANGE_PPU_PARAM = 64,
    /*!< \brief set memory pool buffer for network. networks can share a memory pool buffer.
         the set value is <tt>\ref noe_buffer<tt>  */
    NOE_NETWORK_PROP_SET_MEMORY_POOL = 65,
    /*!< \brief set device index for network.
       Change the network running device which specified in creating network stage.
       The network can be submitted this noe device if the device can access the same video memory
       with creating network device. the value is noe_uint32_t */
    NOE_NETWORK_PROP_SET_DEVICE_INDEX = 66,
    /*!< \brief set priority of network. 0 ~ 255, 0 indicates the lowest priority.
        the value is noe_uint8_t */
    NOE_NETWORK_PROP_SET_PRIORITY = 67,
    /*!< \brief set time out of network. unit: ms . the value is noe_uint32_t */
    NOE_NETWORK_PROP_SET_TIME_OUT = 68,
    /*!< \brief set a memory for partial of full pre-load coeff data to this memory.
       This memory can't be freed until the network is released. the value is noe_buffer */
    NOE_NETWORK_PROP_SET_COEFF_MEMORY = 69,
    /*!< \brief set core index for network. network start with which core of device.
       the value is noe_int32_t data type */
    NOE_NETWORK_PROP_SET_CORE_INDEX = 70,
    /*!< \brief enable probe mode performance function, should be called before noe_prepare_network.
     * the value is noe_bool_e data type, set 1 to enable NPD */
    NOE_NETWORK_PROP_SET_ENABLE_NPD = 71,
    /*!< \brief enable preload coeff into noesram. the value is noe_bool_e data type */
    NOE_NETWORK_PROP_SET_VIPSRAM_PRELOAD = 72,
    /*!< \brief set layer ids that need to be layer dumped. the value is noe_nld_layer_id_t */
    NOE_NETWORK_PROP_SET_LAYER_DUMP_ID = 73,
    /*!< \brief set video memory physical address, the value is noe_video_memory_info_t */
    NOE_NETWORK_PROP_SET_VIDEO_MEMORY = 74,
} noe_network_property_e;

/* \brief The list of property of an input or output.
  * \ingroup group_buffer
  * \version 1.0
 */
typedef enum _noe_buffer_property_e {
    /*!< \brief The quantization format, the returned value is <tt>\ref
            noe_buffer_quantize_format_e </tt> */
    NOE_BUFFER_PROP_QUANT_FORMAT = 0,
    /*!< \brief The number of dimension for this input, the returned value is noe_uint32_t */
    NOE_BUFFER_PROP_NUM_OF_DIMENSION = 1,
    /*!< \brief The size of each dimension for this input,
                the returned value is noe_uint32_t * num_of_dim */
    NOE_BUFFER_PROP_SIZES_OF_DIMENSION = 2,
    /*!< \brief The data format for this input,
                the returned value is <tt>\ref noe_buffer_format_e</tt> */
    NOE_BUFFER_PROP_DATA_FORMAT = 3,
    /*!< \brief The position of fixed point for dynamic fixed point,
                the returned value is noe_uint8_t */
    NOE_BUFFER_PROP_FIXED_POINT_POS = 4,
    /*!< \brief The scale value for TF quantization format, the returned value is noe_float_t */
    NOE_BUFFER_PROP_TF_SCALE = 5,
    /*!< \brief The zero point for TF quantization format, the returned value is noe_uint32_t */
    NOE_BUFFER_PROP_TF_ZERO_POINT = 6,
    /*!< \brief The name for network's inputs and outputs, the returned value is noe_char_t[64] */
    NOE_BUFFER_PROP_NAME = 7,
} noe_buffer_property_e;

/* \brief The list of property of operation noe_buffer type.
  * \ingroup group_buffer
  * \version 1.3
 */
typedef enum _noe_buffer_operation_type_e {
    /*!< \brief None operation </tt> */
    NOE_BUFFER_OPER_TYPE_NONE = 0,
    /*!< \brief Flush the noe buffer </tt> */
    NOE_BUFFER_OPER_TYPE_FLUSH = 1,
    /*!< \brief invalidate the noe buffer </tt> */
    NOE_BUFFER_OPER_TYPE_INVALIDATE = 2,
    NOE_BUFFER_OPER_TYPE_MAX,
} noe_buffer_operation_type_e;

/*! \brief The list of type of noe_buffer.
  * \ingroup group_buffer
  * \version 2.2
 */
typedef enum _noe_buffer_create_prop_e {
    /*!< \brief None operation. invalid type */
    NOE_BUFFER_CREATE_PROP_NONE = 0,
    /*!< \brief Create a NOE buffer for tensor. */
    NOE_BUFFER_CREATE_PROP_IS_TENSOR = 0x01,
    /*!< \brief Create a NOE buffer with 32 bit address. */
    NOE_BUFFER_CREATE_PROP_32BIT_ADDR = 0x02,
    /*!< \brief Create a NOE buffer without NPU MMU mapping. */
    NOE_BUFFER_CREATE_PROP_NO_MMU_MAP = 0x04,
} noe_buffer_create_prop_e;

/*! \brief The list of type of noe_buffer create type.
  * \ingroup group_buffer
  * \version 2.2
 */
typedef enum _noe_buffer_create_type_e {
    /*!< \brief None operation. invalid type */
    NOE_BUFFER_CREATE_NONE = 0,
    /*! \brief Create a NOE buffer with allocate memory from NOE driver. */
    NOE_BUFFER_CREATE_ALLOC_MEM = 1,
    /*! \brief Create a NOE buffer from physical memory. */
    NOE_BUFFER_CREATE_FROM_PHY = 2,
    /*! \brief Create a NOE buffer from user logical memory. */
    NOE_BUFFER_CREATE_FROM_USER_MEM = 3,
    /*! \brief Create a NOE buffer from fd (file descriptor). */
    NOE_BUFFER_CREATE_FROM_FD = 4,
    /*! \brief Create a NOE buffer from another noe_buffer. */
    NOE_BUFFER_CREATE_FROM_BUFFER = 5,
    /*! \brief Create a NOE buffer with lock virtual address. */
    NOE_BUFFER_CREATE_LOCK_VA = 6,
    /*! \brief Create a NOE buffer with fill physical address. */
    NOE_BUFFER_CREATE_FILL_PA = 7,
    /*! \brief A max value support create type */
    NOE_BUFFER_CREATE_MAX
} noe_buffer_create_type_e;

/*! \brief the parameters for noe_buffer
 * \ingroup group_buffer
*/
typedef struct _noe_buffer_param {
    /*!< \brief The number of dimensions specified in *sizes*/
    uint32_t   num_of_dims;
    /*!< \brief The pointer to an array of dimension */
    uint64_t     sizes[8];
    /*!< \brief Data format for the tensor, see <tt>\ref noe_buffer_format_e </tt> */
    noe_enum       data_format;
    /*!< \brief Quantized format see <tt>\ref noe_buffer_quantize_format_e </tt>. */
    noe_enum       quant_format;
    /*<! \brief The union of quantization information */
    union {
        struct {
            /*!< \brief Specifies the fixed point position when the input element type is int16,
                        if 0 calculations are performed in integer math */
            int32_t fixed_point_pos;
        } dfp;
        struct {
            /*!< \brief Scale value for the quantized value */
            float        scale;
            /*!< \brief  A 32 bit integer, in range [0, 255] */
            int32_t        zero_point;
        } affine;
    } quant_data;
} noe_buffer_param_t;

typedef void* noe_network;
typedef void* noe_buffer;

typedef struct _noe_buffer_create_params {
    /*<! \brief The index of the device which own this NOE buffer */
    uint32_t device_index;
    /*!< \brief The type of creating the buffer, see noe_buffer_create_type_e */
    noe_buffer_create_type_e type;
    /* The source of creating noe-buffer, choose by noe_buffer_create_type_e */
    union {
        struct {
            /*The total size of memory should be allocated for the noe-buffer*/
            uint64_t size;
            /*The alignment size of both base address and total size for the buffer of memory */
            uint32_t align;
        } alloc_mem;
        struct {
            /*The type of this physical memory */
            noe_buffer_from_phy_type_e memory_type;
            /*The number of physical table element.
              Physical_num is 1 when create buffer from contiguous phyiscal.*/
            uint32_t physical_num;
            /*Physical address table of NOE. should be wraped for NOE hardware.
            If memory_type is NOE_BUFFER_FROM_PHY_TYPE_HOST, the physical_table is CPU physical.
            If memory_type is NOE_BUFFER_FROM_PHY_TYPE_DEVICE, the physical_table is NPU physical.*/
            uint64_t* physical_table;
            /*The size of physical memory for each physical_table element.*/
            uint64_t* size_table;
        } from_physical;
        struct {
            /* The type of this user memory */
            noe_buffer_from_user_mem_type_e memory_type;
            /*The total size of the buffer.
              The size should be aligned to 64byte(cache line) for easy flash CPU cache*/
            uint64_t size;
            /*The CPU logical address of the noe-buffer */
            void* logical_addr;
        } from_handle;
        struct {
            /*The type of the fd */
            noe_buffer_from_fd_type_e memory_type;
            /*The total size of the buffer*/
            uint64_t size;
            /*fd(file descriptor) value*/
            uint32_t fd_value;
        } from_fd;
        struct {
            /*The new buffer is created from the src_buffer */
            void* src_buffer;
        } from_buffer;
        struct {
            /*The new buffer is created for the src_buffer, the src_buffer should be created from LOCK_VA */
            void* src_buffer;
            /* The offset of src_buffer be filled physical address */
            uint64_t offset;
            /*The total size of memory should be allocated for the noe-buffer*/
            uint64_t size;
        } fill_pa;
    } src;
    /* The property of noe-buffer*/
    noe_buffer_create_prop_e prop;
    union {
        struct {
            /*The tensor information, demension and quant parameters of this buffer */
            noe_buffer_param_t tensor_param;
        } param;
    };
} noe_buffer_create_params_t;

typedef enum _noe_net_create_prop_e {
    NOE_NET_CREATE_PROP_NONE = 0x0,
    /*!< \brief Create network source type is NBG file.
        Should choose one nbg_type for noe_net_create_nbg_type_e. And fill noe_create_network_param_t.nbg */
    NOE_NET_CREATE_PROP_FROM_NBG = 0x1,
    /*!< \brief Create network source type is another network.
       Should choose one net_type for noe_net_create_net_type_e. And fill noe_create_network_param_t.net*/
    NOE_NET_CREATE_PROP_FROM_NETWORK = 0x2,
    /*!< \brief Indicate do not alloc video memory during creating network, do it during preparing network */
    NOE_NET_CREATE_PROP_LAZY_ALLOC = 0x4,
} noe_net_create_prop_e;

typedef enum _noe_net_create_nbg_flash_type_e {
    /*!< \brief invalid none */
    NOE_NET_CREATE_NBG_FLASH_MEM_NONE = 0,
    /*!< \brief NBG file on flash logical memory and create network from this flash logical address */
    NOE_NET_CREATE_NBG_FLASH_MEM_LOGICAL = 1,
    /*!< \brief NBG file on flash physical memory and create network from this flash physical address */
    NOE_NET_CREATE_NBG_FLASH_MEM_PHYSICAL = 2,
} noe_net_create_nbg_flash_type_e;

typedef enum _noe_net_create_nbg_type_e {
    /*!< \brief invalid none */
    NOE_NET_CREATE_NBG_FROM_NONE = 0,
    /*!< \brief Create network from NBG file path */
    NOE_NET_CREATE_NBG_FROM_FILE = 1,
    /*!< \brief Create network from memory address, NBG has been loaded in this memory before */
    NOE_NET_CREATE_NBG_FROM_MEMORY = 2,
    /*!< \brief Create network from flash device or user memory.
      The *data param of noe_create_network means are:
       1. If the NPU's MMU is enabled, the *data means that the CPU's logical address which access the memory.
       2. If the NPU's MMU is disabled, the *data means that the CPU's phyiscal address which access the memory.
       This is for DDR-less project.
       1. Load NBG from flash device. The NBG file should be placed to flash device before running NOELite.
          Pass the NBG size and the location of NBG in flash device to this API.
       2. The NBG file pre-load into user memory which alloc via malloc function, or contiguous physical.
          Advantage: coeff data is not copied again, save more memory than create_network_from_memory type.
          Need enable NOE's MMU when works on Linux.
    */
    NOE_NET_CREATE_NBG_FROM_FLASH = 3,
} noe_net_create_nbg_type_e;

typedef enum _noe_net_create_net_type_e {
    /*!< \brief invalid none */
    NOE_NET_CREATE_NET_NONE = 0,
    /*!< \brief New network share coeff with net.src_network */
    NOE_NET_CREATE_NET_SHARE_COEFF = 1,
} noe_net_create_net_type_e;

typedef struct _noe_create_network_params {
    /*<! \brief The index of device on which the network is created. */
    uint32_t device_index;
    /*! \brief the property of creating network, can multi-property or together */
    noe_net_create_prop_e prop;
    /*!< \brief create network source is NBG file */
    struct {
        noe_net_create_nbg_type_e type;
        union {
            /*!< \brief create network from nbg memory */
            struct {
                void* nbg_memory;
                noe_size_t nbg_size;
            } memory;
            /*!< \brief create network from nbg flash */
            struct {
                noe_net_create_nbg_flash_type_e flash_type;
                union {
                    void* flash_logical;
                    noe_address_t flash_physical;
                };
                uint64_t nbg_size;
            } flash;
            /*!< \brief create network from nbg file path */
            struct {
                /* the path of NBG file in file system */
                void* nbg_path;
                /* the offset of NBG data in file */
                uint64_t offset;
            } file;
        };
    } nbg;
    /*!< \brief create network source is network */
    struct {
        noe_net_create_net_type_e type;
        /*!< \brief create network from network, source network */
        noe_network src_network;
    } net;
} noe_create_network_param_t;

/*! \brief network performance parameter
 * \ingroup group_network
*/
typedef struct _noe_inference_profile {
    /* the time of inference the network, unit us, microsecond */
    uint32_t inference_time;
    /* the NOE's cycle of inference the network */
    uint64_t total_cycle;
} noe_inference_profile_t;

typedef struct _noe_video_memory_info {
    /* Indicate the type of physical adderss */
    noe_buffer_from_phy_type_e type;
    struct {
        noe_address_t physical;
        noe_size_t size;
    } command;
    struct {
        noe_address_t physical;
        noe_size_t size;
    } coeff;
    struct {
        noe_address_t physical;
        noe_size_t size;
    } mem_pool;
    struct {
        noe_address_t physical;
        noe_size_t size;
    } other;
} noe_video_memory_info_t;

/* ========== Section from vip_lite_flexa.h: no noe_ counterparts, none moved ========== */

/* ========== B2 API declarations (after structs; order: vip_lite_common, vip_lite, vip_lite_flexa) ========== */
/* vip_lite_common: no API. */
/* vip_lite (same order as vip_lite.h, only those with noe counterpart): */

/*! \brief Terminate NOE lite driver and shut down hardware. Paired with init.
 * \param ctx Context from noe_init_context
 */
noe_status_t noe_destroy(const noe_context_t ctx);

/*! \brief Queries hardware caps information. Call after noe_init_context.
 * \param ctx      Context from noe_init_context
 * \param property The query property enum (e.g. noe_query_hardware_property_e)
 * \param size     The size of value buffer in bytes
 * \param value    The value buffer for returns
 */
noe_status_t noe_query_hardware(const noe_context_t ctx, noe_enum property, uint32_t size, void* value);

/*! \brief Create an input or output buffer with specified parameters.
 * \param ctx           Context from noe_init_context
 * \param create_param  Pointer to noe_buffer_create_params_t
 * \param size_of_param Size of create_param structure
 * \param buffer        Opaque handle for the new buffer on success
 */
noe_status_t noe_create_buffer(const noe_context_t ctx, noe_buffer_create_params_t* create_param, uint32_t size_of_param, void* buffer);

/*! \brief Destroy a buffer object which was created before.
 * \param ctx    Context from noe_init_context
 * \param buffer The opaque handle of buffer to be destroyed
 */
noe_status_t noe_destroy_buffer(const noe_context_t ctx, void* buffer);

/*! \brief Map a buffer to get the CPU accessible address for read or write.
 * \param ctx    Context from noe_init_context
 * \param buffer The handle of buffer to be mapped
 * \return A pointer to read or write the buffer data, or NULL on failure
 */
void* noe_map_buffer(const noe_context_t ctx, void* buffer);

/*! \brief Unmap a buffer which was mapped before.
 * \param ctx    Context from noe_init_context
 * \param buffer The handle of buffer to be unmapped
 */
noe_status_t noe_unmap_buffer(const noe_context_t ctx, void* buffer);

/*! \brief Operate the noe buffer CPU cache: flush or invalidate.
 * \param ctx       Context from noe_init_context
 * \param buffer    The noe buffer object
 * \param oper_type The type of operation (noe_buffer_operation_type_e: 0=none, 1=flush, 2=invalidate)
 */
noe_status_t noe_flush_buffer(const noe_context_t ctx, void* buffer, noe_enum oper_type);

/*! \brief Create a network object from the given parameters (NBG or another network).
 * \param ctx        Context from noe_init_context
 * \param param      Pointer to noe_create_network_param_t
 * \param param_size Size of param structure in bytes
 * \param network    Opaque handle to the new network on success
 */
noe_status_t noe_create_network(const noe_context_t ctx, void* param, uint32_t param_size, void* network);

/*! \brief Destroy a network object. Release all resources allocated for this network.
 * \param ctx     Context from noe_init_context
 * \param network The opaque handle to the network to be destroyed
 */
noe_status_t noe_destroy_network(const noe_context_t ctx, void* network);

/*! \brief Prepare a network to run on NOE. Call once before execution.
 * \param ctx     Context from noe_init_context
 * \param network The opaque handle to the network to be prepared
 */
noe_status_t noe_prepare_network(const noe_context_t ctx, void* network);

/*! \brief Finish using this network; paired with noe_prepare_network. Release internal resources.
 * \param ctx     Context from noe_init_context
 * \param network The opaque handle to the network to be finished
 */
noe_status_t noe_finish_network(const noe_context_t ctx, void* network);

/*! \brief Configure network property. Must be called before noe_prepare_network.
 * \param ctx      Context from noe_init_context
 * \param network  The network to configure
 * \param property Property enum to set (noe_network_property_e)
 * \param value    Pointer to property value
 */
noe_status_t noe_set_network(const noe_context_t ctx, void* network, noe_enum property, void* value);

/*! \brief Query a property of the network object.
 * \param ctx      Context from noe_init_context
 * \param network  The opaque handle to the network to be queried
 * \param property Property enum to query (noe_network_property_e)
 * \param value    Pointer to memory to store the return value
 */
noe_status_t noe_query_network(const noe_context_t ctx, void* network, noe_enum property, void* value);

/*! \brief Query a property of a specific input of a given network.
 * \param ctx      Context from noe_init_context
 * \param network  The opaque handle to the network to be queried
 * \param index    Which input to query
 * \param property Property to query (noe_buffer_property_e)
 * \param value    Returned value
 */
noe_status_t noe_query_input(const noe_context_t ctx, void* network, uint32_t index, noe_enum property, void* value);

/*! \brief Query a property of a specific output of a given network.
 * \param ctx      Context from noe_init_context
 * \param network  The opaque handle to the network to be queried
 * \param index    Which output to query
 * \param property Property to query (noe_buffer_property_e)
 * \param value    Returned value
 */
noe_status_t noe_query_output(const noe_context_t ctx, void* network, uint32_t index, noe_enum property, void* value);

/* vip_lite_flexa: no noe_ counterpart API. */

#ifdef __cplusplus
}
#endif

#endif // _CIX_NOE_B2_H_
