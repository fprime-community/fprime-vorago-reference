// Copyright 2026 California Institute of Technology
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

// ======================================================================
// \title  GdsSupport.cpp
// \brief  cpp file for GdsSupport subtopology
// ======================================================================

#include "Components/Va416x0/GdsSupport/GdsSupport.hpp"
#include <type_traits>
#include "Components/Va416x0/GdsConsole/GdsConsole.hpp"
#include "Fw/Types/MallocAllocator.hpp"
#include "Types/MemoryAllocation.hpp"
#include "Va416x0/Os/SelectableRawTime/SelectableRawTime.hpp"
#include "config/RawTimeSelection.hpp"

namespace Va416x0 {

namespace GdsSupport {

void preconfigure(Fw::MemAllocator& mallocator) {
    // Allocate memory needed by components
    tlmSend.setup(MemoryAllocation::MEM_ID_GDS_SUPPORT_TLM_SEND, mallocator);
    cmdDisp.setup(MemoryAllocation::MEM_ID_GDS_SUPPORT_CMD_DISP, mallocator);
    // And perform other pre-initialize setup
    gdsStream.setup();
}

void initialize(Fw::MemAllocator& mallocator) {
    // Configure rate group component with zero-initialized contexts
    // Use single-element constructor to fill all elements with 0
    Svc::PassiveRateGroup::ContextArray contexts(0);

    // MainLoop and PassiveRateGroup take the difference of raw times built on RAWTIME_TIMER_SINGLE.
    // This static_assert ensures those raw times are Va416x0Os::SelectableRawTime: it honors the
    // requested source and rejects a difference of raw times built on different sources. Another
    // selection could ignore the source or reinterpret a raw time of another type.
    static_assert(std::is_same<Os::Selected::RawTime, Va416x0Os::SelectableRawTime>::value,
                  "Os::Selected::RawTime must be Va416x0Os::SelectableRawTime to honor RAWTIME_TIMER_SINGLE");

    // Notice: the timer source must match between MainLoop and
    // PassiveRateGroup configuration.
    // Parameter raw_time_source in MainLoop::configure function declaration
    // has a default value of Os::RAWTIME_TIMER_SINGLE.
    rateGroup.configure(contexts, Os::RAWTIME_TIMER_SINGLE);
}

}  // namespace GdsSupport

}  // namespace Va416x0

Va416x0Svc::VectorTable* const va416x0_vector_table_instance = &Va416x0::GdsSupport::vectorTable;
Va416x0::GdsStream* Va416x0::gdsStreamInstance = &Va416x0::GdsSupport::gdsStream;
