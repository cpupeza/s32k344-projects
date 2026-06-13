#include <cstdint>
#include <cstring>

// Provided by linker script
extern std::uint32_t _estack;
extern std::uint32_t _sidata;
extern std::uint32_t _sdata;
extern std::uint32_t _edata;
extern std::uint32_t _sbss;
extern std::uint32_t _ebss;

// C++ static constructors
extern void (*__init_array_start[])();
extern void (*__init_array_end[])();

extern int main();

// Forward declarations for handlers defined in this file
extern "C" {
    void Reset_Handler();
    void Default_Handler();

    // Weak aliases — override in application code as needed
    void NMI_Handler()            __attribute__((weak, alias("Default_Handler")));
    void HardFault_Handler()      __attribute__((weak, alias("Default_Handler")));
    void MemManage_Handler()      __attribute__((weak, alias("Default_Handler")));
    void BusFault_Handler()       __attribute__((weak, alias("Default_Handler")));
    void UsageFault_Handler()     __attribute__((weak, alias("Default_Handler")));
    void SVC_Handler()            __attribute__((weak, alias("Default_Handler")));
    void DebugMon_Handler()       __attribute__((weak, alias("Default_Handler")));
    void PendSV_Handler()         __attribute__((weak, alias("Default_Handler")));
    void SysTick_Handler()        __attribute__((weak, alias("Default_Handler")));
}

// Interrupt vector table — placed at .isr_vector by the linker script
__attribute__((section(".isr_vector"), used))
static const void* vector_table[] = {
    reinterpret_cast<void*>(&_estack),  // Initial stack pointer
    reinterpret_cast<void*>(Reset_Handler),
    reinterpret_cast<void*>(NMI_Handler),
    reinterpret_cast<void*>(HardFault_Handler),
    reinterpret_cast<void*>(MemManage_Handler),
    reinterpret_cast<void*>(BusFault_Handler),
    reinterpret_cast<void*>(UsageFault_Handler),
    nullptr, nullptr, nullptr, nullptr,     // Reserved
    reinterpret_cast<void*>(SVC_Handler),
    reinterpret_cast<void*>(DebugMon_Handler),
    nullptr,                                // Reserved
    reinterpret_cast<void*>(PendSV_Handler),
    reinterpret_cast<void*>(SysTick_Handler),
    // Device-specific IRQs — add S32K344 peripheral handlers here as needed
};

extern "C" void Reset_Handler() {
    // Copy .data from flash to RAM
    std::memcpy(&_sdata, &_sidata,
                reinterpret_cast<std::uintptr_t>(&_edata) -
                reinterpret_cast<std::uintptr_t>(&_sdata));

    // Zero .bss
    std::memset(&_sbss, 0,
                reinterpret_cast<std::uintptr_t>(&_ebss) -
                reinterpret_cast<std::uintptr_t>(&_sbss));

    // Call C++ static constructors
    for (auto fn = __init_array_start; fn < __init_array_end; ++fn) {
        (*fn)();
    }

    main();

    // main() should never return on bare metal
    for (;;) {}
}

extern "C" void Default_Handler() {
    // Trap unhandled interrupts — set a breakpoint here during debugging
    for (;;) {}
}
