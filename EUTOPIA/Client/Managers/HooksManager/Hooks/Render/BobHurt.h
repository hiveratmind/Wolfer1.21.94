#pragma once
#include "../FuncHook.h"

class doBobHurt : public FuncHook {
   private:
    using func_t = void*(__thiscall*)(void*, glm::mat4*);
    static inline func_t oFunc;

    static void* doBobHurtCallback(void* _this, glm::mat4* matrix) {
        auto result = oFunc(_this, matrix);
        return result;
    }

   public:
    doBobHurt() {
        OriginFunc = (void*)&oFunc;
        func = (void*)&doBobHurtCallback;
    }
};
