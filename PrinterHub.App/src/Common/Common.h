#pragma once
#include <string>
#include "core/define.h"

#ifndef LTIME_SET_FORMAT
#define LTIME_SET_FORMAT  L"%Y-%m-%d %H:%M:%S"
#endif

namespace PrinterHub::App::Common
{
    template <typename T>
    CString ToCString(const T& val) {
        // Trường hợp là CString sẵn rồi
        if constexpr (std::is_same_v<T, CString>) {
            return val;
        }
        // Trường hợp là std::string
        else if constexpr (std::is_same_v<T, std::string>) {
            return CString(val.c_str());
        }
        // Trường hợp là chuỗi hằng (const char*)
        else if constexpr (std::is_same_v<T, const char*> || std::is_same_v<T, char*>) {
            return CString(val);
        }
        else if constexpr (std::is_same_v<T, std::time_t>) {
            if (val == 0) return _T("N/A"); // Xử lý trường hợp ngày trống

            struct tm timeinfo;
            // Dùng localtime_s để đảm bảo thread-safe (Windows khuyến cáo)
            if (localtime_s(&timeinfo, &val) != 0) return _T("Invalid Date");

            wchar_t buffer[64];
            // Định dạng: YYYY-MM-DD HH:MM:SS
            std::wcsftime(buffer, 64, LTIME_SET_FORMAT, &timeinfo);
            return CString(buffer);
        }
        // Trường hợp là kiểu số (int, double, float)
        else if constexpr (std::is_arithmetic_v<T>) {
            if constexpr (std::is_same_v<T, bool>) {
                return val ? _T("True") : _T("False");
            }
            else {
                return CString(std::to_wstring(val).c_str());
            }
        }
        // Trường hợp không xác định
        else {
           // static_assert(always_false<T>::value, "Kieu du lieu chua duoc ho tro chuyen doi sang CString!");
            return _T("");
        }
    }
    
    inline std::string ToStdString(const CString& val)
    {
        CT2A ascii(val);
        return std::string(ascii);
    }


    inline bool LoadImageFromResource(CImage* pImage, UINT nID, LPCTSTR lpszType) {
        HINSTANCE hInst = AfxGetResourceHandle();
        HRSRC hRsrc = ::FindResource(hInst, MAKEINTRESOURCE(nID), lpszType);
        if (!hRsrc) return false;

        DWORD dwSize = ::SizeofResource(hInst, hRsrc);
        LPVOID lpRes = ::LockResource(::LoadResource(hInst, hRsrc));
        if (!lpRes) return false;

        HGLOBAL hGlobal = ::GlobalAlloc(GMEM_MOVEABLE, dwSize);
        LPVOID lpBuffer = ::GlobalLock(hGlobal);
        memcpy(lpBuffer, lpRes, dwSize);
        ::GlobalUnlock(hGlobal);

        IStream* pStream = NULL;
        if (::CreateStreamOnHGlobal(hGlobal, TRUE, &pStream) == S_OK) {
            pImage->Load(pStream);
            pStream->Release();
            return true;
        }
        return false;
    }
}
