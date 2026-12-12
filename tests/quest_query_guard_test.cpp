#include "../src/engine/quest_query_guard.h"

#include <cassert>
#include <cstdint>
#include <sys/mman.h>
#include <unistd.h>

namespace {
std::uintptr_t vtable[DomEngine::QuestQueryGuard::ProcessEventVTableSlot / sizeof(std::uintptr_t) + 1]{};
struct Receiver { std::uintptr_t vptr; };
void Dispatch() {}
}

int main() {
    Mem::Init();
    constexpr std::uint64_t identity = 0x100000002ULL;
    Receiver receiver{reinterpret_cast<std::uintptr_t>(vtable)};
    vtable[DomEngine::QuestQueryGuard::ProcessEventVTableSlot / sizeof(std::uintptr_t)] =
        reinterpret_cast<std::uintptr_t>(&Dispatch);
    const auto object = reinterpret_cast<std::uintptr_t>(&receiver);
    using DomEngine::QuestQueryGuard::CanInvoke;
    assert(CanInvoke(object, identity, identity, true));
    assert(!CanInvoke(object, identity, identity + 1, true));
    assert(!CanInvoke(object, identity, identity, false));
    assert(!CanInvoke(object, 0, 0, true));
    assert(!CanInvoke(0, identity, identity, true));

    vtable[DomEngine::QuestQueryGuard::ProcessEventVTableSlot / sizeof(std::uintptr_t)] = 0;
    assert(!CanInvoke(object, identity, identity, true));
    receiver.vptr = 0;
    assert(!CanInvoke(object, identity, identity, true));

    const long size = sysconf(_SC_PAGESIZE);
    assert(size > 0);
    void* page = mmap(nullptr, static_cast<std::size_t>(size), PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    assert(page != MAP_FAILED);
    assert(munmap(page, static_cast<std::size_t>(size)) == 0);
    assert(!CanInvoke(reinterpret_cast<std::uintptr_t>(page), identity, identity, true));
}
