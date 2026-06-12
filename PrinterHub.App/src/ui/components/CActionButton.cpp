#include "pch.h"
#include "CActionButton.h"


namespace PrinterHub::App
{
    IMPLEMENT_DYNAMIC(CActionButton, CButton)

    void CActionButton::OnMouseMove(UINT nFlags, CPoint point)
    {
        if (!m_bHover)
        {
            m_bHover = true;

            TRACKMOUSEEVENT tme{};
            tme.cbSize = sizeof(TRACKMOUSEEVENT);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = GetSafeHwnd();

            ::TrackMouseEvent(&tme);

            Invalidate();
        }

        CButton::OnMouseMove(nFlags, point);
    }

    LRESULT CActionButton::OnMouseLeave(WPARAM, LPARAM)
    {
        m_bHover = false;
        Invalidate();
        return 0;
    }

    void CActionButton::OnLButtonDown(UINT nFlags, CPoint point)
    {
        m_bPressed = true;
        Invalidate();

        CButton::OnLButtonDown(nFlags, point);
    }

    void CActionButton::OnLButtonUp(UINT nFlags, CPoint point)
    {
        m_bPressed = false;
        Invalidate();
        CButton::OnLButtonUp(nFlags, point);
    }

    CActionButton::CActionButton()
    {
        m_backgroundColor = RGB(255, 255, 255);
    }

    void CActionButton::PreSubclassWindow()
    {
        CButton::PreSubclassWindow();
        ModifyStyle(0, BS_OWNERDRAW);
    }

    BEGIN_MESSAGE_MAP(CActionButton, CButton)
        ON_WM_MOUSEMOVE()
        ON_MESSAGE(WM_MOUSELEAVE, OnMouseLeave)
        ON_WM_LBUTTONDOWN()
        ON_WM_LBUTTONUP()
        ON_CONTROL_REFLECT(BN_CLICKED, &CActionButton::OnBtnClicked)
    END_MESSAGE_MAP()

    void CActionButton::OnBtnClicked()
    {
        if (m_clickHandler)
        {
            m_clickHandler();
        }
    }

    void CActionButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
    {
        CDC dc;
        dc.Attach(lpDrawItemStruct->hDC);

        CRect rect = lpDrawItemStruct->rcItem;

        auto bg = m_backgroundColor;
        if (!m_bIsInteractive)
        {
            // grey 
            bg = RGB(200, 200, 200);
        }
        
        if (m_bPressed)
        {
            bg = DarkenColor(bg, 20);
        }
        else if (m_bHover)
        {
            bg = LightenColor(bg, 30);
        }

        dc.FillSolidRect(rect, bg);

        dc.SetBkMode(TRANSPARENT);
        dc.SetTextColor(GetContrastColor(bg));

        CString text;
        GetWindowText(text);
        if (m_text.IsEmpty())
        {
            m_text = text;
        }

        dc.DrawText(m_text, rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

        dc.Detach();
    }

    COLORREF CActionButton::DarkenColor(COLORREF color, float factor) const
    {
        factor = max(0.0f, min(1.0f, factor/100));

        BYTE r = GetRValue(color);
        BYTE g = GetGValue(color);
        BYTE b = GetBValue(color);

        r = static_cast<BYTE>(r * (1.0f - factor));
        g = static_cast<BYTE>(g * (1.0f - factor));
        b = static_cast<BYTE>(b * (1.0f - factor));

        return RGB(r, g, b);
    }

    COLORREF CActionButton::LightenColor(COLORREF color, float factor) const
    {
        factor = max(0.0f, min(1.0f, factor / 100));

        BYTE r = GetRValue(color);
        BYTE g = GetGValue(color);
        BYTE b = GetBValue(color);

        r = static_cast<BYTE>(r + (255 - r) * factor);
        g = static_cast<BYTE>(g + (255 - g) * factor);
        b = static_cast<BYTE>(b + (255 - b) * factor);

        return RGB(r, g, b);
    }

    COLORREF CActionButton::GetContrastColor(COLORREF bgColor) const
    {
        int r = GetRValue(bgColor);
        int g = GetGValue(bgColor);
        int b = GetBValue(bgColor);

        // Công thức luminance chuẩn
        int luminance = (299 * r + 587 * g + 114 * b) / 1000;

        return (luminance > 128) ? RGB(0, 0, 0) : RGB(255, 255, 255);
    }

    COLORREF CActionButton::GetBackgroundColorByStyle(ButtonStyle style) const
    {
        switch (style)
        {
        case ButtonStyle::Normal:
            return RGB(255, 255, 255);
        case ButtonStyle::Primary:
            return RGB(0, 122, 255);
        case ButtonStyle::Danger:
            return RGB(255, 51, 51);
        case ButtonStyle::Success:
            return RGB(0, 153, 0);
        default:
            return RGB(255, 255, 255);
        }
    }

    void CActionButton::Initialize(UINT ID, CWnd* parent, std::function<void()> clickHandler, ButtonStyle style,
                                   const CString& text)
    {
        SubclassDlgItem(ID, parent);
        m_clickHandler = std::move(clickHandler);
        m_style = style;
        m_backgroundColor = GetBackgroundColorByStyle(style);
        m_text = text;
        //Create(text, WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, CRect(0, 0, 100, 30), parent, ID);
    }

    void CActionButton::OnButtonClicked(std::function<void()> clickHandler)
    {
        m_clickHandler = std::move(clickHandler);
    }

    void CActionButton::SetText(const CString& text)
    {
        m_text = text;
        Invalidate();
    }

    void CActionButton::SetStyle(ButtonStyle style)
    {
        m_style = style;
        m_backgroundColor = GetBackgroundColorByStyle(style);
        Invalidate();
    }

    void CActionButton::SetInteractive(bool interactive)
    {
        m_bIsInteractive = interactive;
        EnableWindow(interactive);
        Invalidate();
    }
}
