# Copyright 2026 California Institute of Technology
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

####
# project-config/CMakeLists.txt:
#
# Sets a list of source files for cmake to process as part of autocoding.
####

set(CONSOLE_IMPLEMENTATION Components_Va416x0_GdsConsole)
# GdsConsole is not available for Linux platform builds so stub out the console implementation
if ((BUILD_TESTING) OR (FPRIME_PLATFORM STREQUAL "Linux"))
    set(CONSOLE_IMPLEMENTATION Os_Console_Posix)
endif ()

register_fprime_config(
        project-config
    CONFIGURATION_OVERRIDES
        "${CMAKE_CURRENT_LIST_DIR}/AcConstants.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/ComCfg.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/CommandDispatcherImplCfg.hpp"
        "${CMAKE_CURRENT_LIST_DIR}/FpConfig.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/FpConfig.h"
        "${CMAKE_CURRENT_LIST_DIR}/FpConstants.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/PlatformCfg.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/ProfilerCfg.hpp"
        "${CMAKE_CURRENT_LIST_DIR}/TlmChanImplCfg.hpp"
        "${CMAKE_CURRENT_LIST_DIR}/PrmDbImplCfg.hpp"
        "${CMAKE_CURRENT_LIST_DIR}/MemoryAllocation.fpp"
    INTERFACE
    # Os::RawTime is the va416x0 platform's choice, Va416x0_Os_SelectableRawTime: each Os::RawTime is TimerRawTime or
    # TimerSingleRawTime according to the RawTimeSource it is constructed on
    CHOOSES_IMPLEMENTATIONS
        "${CONSOLE_IMPLEMENTATION}"
)
