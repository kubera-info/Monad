#pragma once
#ifndef _MONAD_CONVERT_H_
    #define _MONAD_CONVERT_H_

    #include <string>

float FloatFromString(std::wstring const& s);
bool BoolFromString(std::wstring const& s);
ULONG_PTR ULongPtrFromString(std::wstring const& s);
UINT UIntFromString(std::wstring const& s);
std::wstring StringFromHRESULT(HRESULT pHr);
std::wstring StringFromULongPtr(ULONG_PTR pUL);

#endif // _MONAD_CONVERT_H_