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


#ifndef NOE_LOGGING_H
#define NOE_LOGGING_H

#include <cstdio>
#include <string>
#include <mutex>
#include <atomic>

enum LogLevel {
    LOG_DEBUG = 0,
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR,
    LOG_NONE
};

struct LoggerConfig {
    std::atomic<LogLevel> level{LOG_INFO};
    bool use_stderr = true;
};

LoggerConfig& get_logger_config();

void set_log_level(LogLevel level);

void init_log_level_from_env();

void log_message(LogLevel level, const char* file, int line, const char* format, ...);

#define LOG_DEBUG(...) \
    do { \
        if (get_logger_config().level <= LOG_DEBUG) { \
            log_message(LOG_DEBUG, __FILE__, __LINE__, __VA_ARGS__); \
        } \
    } while(0)

#define LOG_INFO(...) \
    do { \
        if (get_logger_config().level <= LOG_INFO) { \
            log_message(LOG_INFO, __FILE__, __LINE__, __VA_ARGS__); \
        } \
    } while(0)

#define LOG_WARNING(...) \
    do { \
        if (get_logger_config().level <= LOG_WARNING) { \
            log_message(LOG_WARNING, __FILE__, __LINE__, __VA_ARGS__); \
        } \
    } while(0)

#define LOG_ERROR(...) \
    do { \
        if (get_logger_config().level <= LOG_ERROR) { \
            log_message(LOG_ERROR, __FILE__, __LINE__, __VA_ARGS__); \
        } \
    } while(0)

#endif // NOE_LOGGING_H
