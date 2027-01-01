#include "SlangContext.h"

#include <array>

#include "../Allocator/Allocator.h"

void SlangContext::createSlangSession() {
    slang::createGlobalSession(slangGlobalSession.writeRef());
    auto slangTargets{
        std::to_array<slang::TargetDesc>({
            {
                .format = SLANG_SPIRV,
                .profile = slangGlobalSession->findProfile("spirv_1_6")
            }
        })
    };
    auto slangOptions{
        std::to_array<slang::CompilerOptionEntry>({
            {
                slang::CompilerOptionName::EmitSpirvDirectly,
                {slang::CompilerOptionValueKind::Int, 1}
            }
        })
    };
    slang::SessionDesc slangSessionDesc{
        .targets = slangTargets.data(),
        .targetCount = static_cast<SlangInt>(slangTargets.size()),
        .defaultMatrixLayoutMode = SLANG_MATRIX_LAYOUT_COLUMN_MAJOR,
        .compilerOptionEntries = slangOptions.data(),
        .compilerOptionEntryCount = static_cast<uint32_t>(slangOptions.size())
    };
    slangGlobalSession->createSession(slangSessionDesc, slangSession.writeRef());
}
