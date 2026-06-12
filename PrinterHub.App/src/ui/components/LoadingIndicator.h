#pragma once

#include "pch.h"
#include <memory>

class CWnd;
class CStatic;

namespace PrinterHub::App
{
    class LoadingIndicator
    {
    public:
        explicit LoadingIndicator(CWnd* pParentWindow, UINT nStaticControlID);

        ~LoadingIndicator();

        void Initialize();

        void HandleTimer();

        void StartLoading();

        void StopLoading();

        bool IsLoading() const;

    private:
        // Parent window for control access
        CWnd* m_pParentWindow;

        // Resource ID of the static label to animate
        UINT m_nStaticControlID;

        // Font for Segoe Boot Semilight characters
        CFont m_fontLoading;

        // Current animation frame index (0-75 for Segoe MDL2 Assets)
        int m_nFrameIndex;

        bool m_bIsLoading;

        static constexpr int TOTAL_FRAMES = 76;

        // Timer ID for loading animation
        static constexpr UINT TIMER_ID = 1001;

        // Timer interval in milliseconds
        static constexpr UINT TIMER_INTERVAL = 20;

        CStatic* GetStaticControl() const;
    };
}

