#include "globals.hpp"
#include "resolver.hpp"
#include "api.hpp"

// --- Main Logic ---
// This is the "main" function of our shellcode.
DECL_SHELLCODE int main_logic()
{
    // --- Resolve Modules ---
    uintptr_t user32_base = resolver::find_module(W_HASH(L"user32.dll"), "user32.dll");
    uintptr_t kernel32_base = resolver::find_module(W_HASH(L"kernel32.dll"), NULL);

    if (!user32_base || !kernel32_base)
    {
        return 0;
    }

    //  --- Resolve Functions ---
    auto pMessageBoxA = resolver::get_api<api::MessageBoxA_t>(user32_base, C_HASH("MessageBoxA"));

    if (!pMessageBoxA)
    {
        return 0; // Cannot find required functions
    }

    // --- Use Resolved Functions and Strings ---
    // The linker places these strings in the .rdata section for us.
    // Because .rdata is inside our shellcode blob, we can use them directly.
    const char *message = "C++ shellcode is running!";
    const char *caption = "Success!";

    pMessageBoxA(NULL, message, caption, MB_OK | MB_ICONINFORMATION);
}

// --- Shellcode Entry Point ---
// This is the function called by our assembly prologue.
extern "C" DECL_SHELLCODE void entry()
{
    main_logic();
}
