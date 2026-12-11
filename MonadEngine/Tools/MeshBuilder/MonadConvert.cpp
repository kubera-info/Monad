#include "DXUT.h"
#include <string>
#include <exception>
#include <sstream>
#include <algorithm>

struct CParseStream : public std::wistringstream
{
    CParseStream(std::wstring const& s)
        : std::wistringstream(s)
    {
        imbue(std::locale::classic());
    }
    void ThrowIfFail()
    {
        if (bad())
            throw std::bad_cast();
    }
};

struct CIntoStream : public std::wostringstream
{
    CIntoStream()
    {
        imbue(std::locale::classic());
    }
};

float FloatFromString(std::wstring const& s)
{
    float t;
    CParseStream iss(s);
    iss >> t;
    iss.ThrowIfFail();

    return t;
}

ULONG_PTR ULongPtrFromString(std::wstring const& s)
{
    ULONG_PTR t;
    CParseStream iss(s);
    iss >> t;
    iss.ThrowIfFail();

    return t;
}

UINT UIntFromString(std::wstring const& s)
{
    UINT t;
    CParseStream iss(s);
    iss >> t;
    iss.ThrowIfFail();

    return t;
}

bool BoolFromString(std::wstring const& s)
{
    bool t;
    std::wstring tmpLower(s);
    std::transform(
        tmpLower.begin(), tmpLower.end(),
        tmpLower.begin(),
        towlower);
    CParseStream iss(tmpLower);
    iss >> t;
    iss.ThrowIfFail();

    return t;
}

std::wstring StringFromHRESULT(HRESULT pHr)
{
    CIntoStream oss;
    oss << std::hex;
    oss << pHr;

    return oss.str();
}

std::wstring StringFromULongPtr(ULONG_PTR pUL)
{
    CIntoStream oss;
    oss << pUL;

    return oss.str();
}
