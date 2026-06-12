#include "pch.h"
#include "LoadingIndicator.h"
#include "afxwin.h"

namespace PrinterHub::App
{
    LoadingIndicator::LoadingIndicator(CWnd* pParentWindow, UINT nStaticControlID)
        : m_pParentWindow(pParentWindow),
          m_nStaticControlID(nStaticControlID),
          m_nFrameIndex(0),
          m_bIsLoading(false)
    {
    }

    LoadingIndicator::~LoadingIndicator()
    {
        if (m_bIsLoading && m_pParentWindow)
        {
            m_pParentWindow->KillTimer(TIMER_ID);
        }
    }

    void LoadingIndicator::Initialize()
    {
        m_fontLoading.CreateFont(
            48,                         // Height
            0, 0, 0,                    // Width, Escape, Orientation
            FW_NORMAL,                  // Weight
            FALSE, FALSE, FALSE,        // Italic, Underline, Strikeout
            DEFAULT_CHARSET,            // Charset
            OUT_DEFAULT_PRECIS,         // Output precision
            CLIP_DEFAULT_PRECIS,        // Clip precision
            DEFAULT_QUALITY,            // Quality
            DEFAULT_PITCH | FF_DONTCARE,// Pitch and family
            _T("Segoe Boot Semilight")  // Font name
        );

        // Apply font to the static control
        CStatic* pStatic = GetStaticControl();
        if (pStatic)
        {
            pStatic->SetFont(&m_fontLoading);
            pStatic->ShowWindow(SW_HIDE); // Initially hidden
        }
    }

    void LoadingIndicator::HandleTimer()
    {
        if (!m_bIsLoading)
        {
            return;
        }

        // Update frame index
        m_nFrameIndex = (m_nFrameIndex + 1) % TOTAL_FRAMES;

        // Create animated character (Segoe Boot character codes E100 + frame)
        wchar_t szCurrentFrame[2] = { 0 };
        szCurrentFrame[0] = 0xE100 + m_nFrameIndex;

        // Update the static control text
        CStatic* pStatic = GetStaticControl();
        if (pStatic)
        {
            pStatic->SetWindowText(szCurrentFrame);
        }
    }

    void LoadingIndicator::StartLoading()
    {
        if (m_bIsLoading)
        {
            return; // Already loading
        }

        m_bIsLoading = true;
        m_nFrameIndex = 0;

        CStatic* pStatic = GetStaticControl();
        if (pStatic)
        {
            pStatic->ShowWindow(SW_SHOW);
        }

        if (m_pParentWindow)
        {
            m_pParentWindow->SetTimer(TIMER_ID, TIMER_INTERVAL, nullptr);
        }
    }

    void LoadingIndicator::StopLoading()
    {
        if (!m_bIsLoading)
        {
            return; // Not loading
        }

        m_bIsLoading = false;

        if (m_pParentWindow)
        {
            m_pParentWindow->KillTimer(TIMER_ID);
        }

        CStatic* pStatic = GetStaticControl();
        if (pStatic)
        {
            pStatic->ShowWindow(SW_HIDE);
        }
    }

    bool LoadingIndicator::IsLoading() const
    {
        return m_bIsLoading;
    }

    CStatic* LoadingIndicator::GetStaticControl() const
    {
        if (!m_pParentWindow)
        {
            return nullptr;
        }

        CWnd* pWnd = m_pParentWindow->GetDlgItem(m_nStaticControlID);
        return static_cast<CStatic*>(pWnd);
    }
}

