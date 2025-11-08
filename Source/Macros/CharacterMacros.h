#pragma once
#include <iostream>

#define CreateMacroFunction(name, ret_type, param_def, ...) \
    inline const auto name = [__VA_ARGS__]param_def -> ret_type

namespace CharacterMacros {

	CreateMacroFunction(IsDifferent, bool, (const auto& A, const auto& B)) {
		return A != B;
	};
	CreateMacroFunction(Set_PreviousAndNewValues, void, (auto& NewValue, auto& PrevValue)) {
		NewValue = PrevValue;
	};
}



//#define ML_IsDifferent(a,b)\
//	([&]()->bool{\
//	return a==b;\
//	}())\

//#define CreateMacro(name,condition)\
//	auto name = [](const auto& a,const auto& b,const auto&... args){return condition;}
//
//#define CreateMacroFunction(name,condition,...)\
//	auto name = [__VA_ARGS__](const auto& a,const auto& b,const auto&... args){return condition;}
//
//
//#define CreateMacroFunction_Tuple(name,ret_type,condition, ...) \
//    auto name = [config = std::make_tuple(__VA_ARGS__)](const auto&... args)->ret_type { \
//        const auto& [is_Jump, is_run] = config; \
//        return condition; \
    //}


	//CreateMacroFunction_Universal(maxW, bool, (const int& a, const int& b), a > b);
	//res = maxW(1,2);
