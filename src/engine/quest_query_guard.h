#pragma once

#include "../utils/memory.h"
#include <cstdint>

namespace DomEngine::QuestQueryGuard {

// The reviewed Linux build's UObject::ProcessEvent dispatches through this
// vtable slot. Check the receiver immediately before entering game code: a
// component can be destroyed or replaced between two catalog queries.
constexpr std::uintptr_t ProcessEventVTableSlot = 0x270;

inline bool CanInvoke(std::uintptr_t component, std::uint64_t expectedIdentity,
                      std::uint64_t currentIdentity, bool live) {
    if (!component || !expectedIdentity || expectedIdentity != currentIdentity || !live) return false;
    std::uintptr_t vtable = 0, dispatch = 0;
    if (!Mem::SafeRead(component, vtable) ||
        !Mem::InImage(reinterpret_cast<const void*>(vtable)) ||
        !Mem::SafeRead(vtable + ProcessEventVTableSlot, dispatch) ||
        !Mem::InImage(reinterpret_cast<const void*>(dispatch))) return false;
    return true;
}

}
