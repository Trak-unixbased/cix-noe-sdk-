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

#ifndef _CIX_NOE_COMMON_H_
#define _CIX_NOE_COMMON_H_

#include <stdint.h>

/*
 * On the v3 branch the shared primitives (context_handle_t / noe_context_t
 * typedefs and the noe_status_t result-code enum) already live in
 * cix_noe_standard_api.h. cix_noe_b2.h and cix_noe_llm.h (ported from the b2
 * branch) include this header to pull those types in; rather than duplicate the
 * definitions here, just re-export them from the existing standard API header.
 */
#include "cix_noe_standard_api.h"

#endif // _CIX_NOE_COMMON_H_
