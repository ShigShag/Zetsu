#ifndef RESOLVER_H
#define RESOLVER_H

#include <windows.h>
#include <winternl.h>

#include "globals.hpp"
#include "helper.hpp"
#include "constexpr.hpp"
#include "api.hpp"

namespace resolver
{
    // Finds the address of a function within a module by its hash.
    DECL_SHELLCODE uintptr_t find_api(uintptr_t module_base, uint32_t hash)
    {
        IMAGE_DOS_HEADER *dos_header = (IMAGE_DOS_HEADER *)module_base;
        IMAGE_NT_HEADERS *nt_headers = (IMAGE_NT_HEADERS *)(module_base + dos_header->e_lfanew);
        IMAGE_EXPORT_DIRECTORY *export_dir = (IMAGE_EXPORT_DIRECTORY *)(module_base + nt_headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);

        uint32_t *names = (uint32_t *)(module_base + export_dir->AddressOfNames);
        uint16_t *ordinals = (uint16_t *)(module_base + export_dir->AddressOfNameOrdinals);
        uint32_t *functions = (uint32_t *)(module_base + export_dir->AddressOfFunctions);

        // Iterate through the exported function names
        for (uint32_t i = 0; i < export_dir->NumberOfNames; ++i)
        {
            char *func_name = (char *)(module_base + names[i]);

            if (helper::char_hash_inline(func_name) == hash)
            {
                return module_base + functions[ordinals[i]];
            }
        }
        return 0; // Not found
    }

    // Finds the base address of a loaded module (DLL) by its hash.
    DECL_SHELLCODE uintptr_t find_module(uint32_t hash, const char *dll_name)
    {
        // Get the PEB address from the TEB
        PEB *peb = (PEB *)__readgsqword(0x60);
        PEB_LDR_DATA *ldr = peb->Ldr;
        LIST_ENTRY *list_head = &ldr->InMemoryOrderModuleList;
        LIST_ENTRY *list_entry = list_head->Flink;

        // Iterate through the loaded modules
        while (list_entry != list_head)
        {
            PLDR_DATA_TABLE_ENTRY dllEntry = CONTAINING_RECORD(list_entry, LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);

            UNICODE_STRING *dllNameUnicode = &dllEntry->FullDllName;

            if (dllNameUnicode->Length && dllNameUnicode->Buffer)
            {
                // Find the start of the DLL name (after the last backslash, if one is present)
                WCHAR *dllName = dllNameUnicode->Buffer;
                USHORT length = dllNameUnicode->Length / sizeof(WCHAR);

                WCHAR *lastSlash = NULL;
                for (USHORT i = 0; i < length; i++)
                {
                    if (dllName[i] == L'\\')
                    {
                        // Advance to the character after the backslash
                        lastSlash = &dllName[i + 1];
                    }
                }

                // If a backslash was found, update dllName
                if (lastSlash)
                {
                    dllName = lastSlash;
                }

                if (helper::wchar_hash_inline(dllName) == hash)
                {
                    return (uintptr_t)dllEntry->DllBase;
                }
            }
            list_entry = list_entry->Flink;
        }

        if (dll_name != NULL)
        {
            // If up to this point the lib was not found assume that it was not loaded into memory yet -> Use LoadLibrary to load it
            uintptr_t p_kernel32_base = find_module(W_HASH(L"kernel32.dll"), NULL);

            if (p_kernel32_base == 0)
            {
                return 0;
            }

            uintptr_t p_load_library = find_api(p_kernel32_base, C_HASH("LoadLibraryA"));

            if (p_load_library == 0)
            {
                return 0;
            }

            return (uintptr_t)reinterpret_cast<api::LoadLibraryA_t>(p_load_library)(dll_name);
        }

        return 0;
    }

    // Template helper to get a typed function pointer.
    template <typename T>
    DECL_SHELLCODE T get_api(uintptr_t module_base, uint32_t hash)
    {
        return (T)find_api(module_base, hash);
    }
} // namespace resolver

#endif