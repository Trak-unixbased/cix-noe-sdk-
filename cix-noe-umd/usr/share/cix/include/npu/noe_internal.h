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

#ifndef _CIX_NOE_INTERNAL_API_H_
#define _CIX_NOE_INTERNAL_API_H_

#include "backend_adapter.h"
#include <memory>
#include <mutex>

#define NOE_CHECK(expr) \
    do { \
        noe_status_t _status = (expr); \
        if (_status != NOE_STATUS_SUCCESS) { \
            return _status; \
        } \
    } while(0)

// struct noe_context;

struct noe_context_impl {
    noe_device_t device_type;
    std::unique_ptr<BackendAdapter> adapter;

    bool initialized = false;

    std::string backend_error;
    mutable std::mutex error_mutex;
};

struct noe_context {
    std::unique_ptr<noe_context_impl> impl;
};

/* Exported so cix_noe_b2.cpp / cix_noe_llm.cpp (ported from b2 DPTSW-23254)
 * can share the same context validation used by noe_api.cpp. */
noe_status_t validate_context(const noe_context_t ctx);

#endif // _CIX_NOE_INTERNAL_API_H_
