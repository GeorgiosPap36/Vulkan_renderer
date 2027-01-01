#ifndef SHADER_INSTANCE_H
#define SHADER_INSTANCE_H


#include "slang/slang.h"
#include "slang/slang-com-ptr.h"


class SlangContext {

public:
    Slang::ComPtr<slang::IGlobalSession> slangGlobalSession;
    Slang::ComPtr<slang::ISession> slangSession;

    void createSlangSession();
};


#endif