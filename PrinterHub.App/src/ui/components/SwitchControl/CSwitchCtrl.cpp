#include "pch.h"
#include "CSwitchCtrl.h"

namespace PrinterHub::App
{
    IMPLEMENT_DYNAMIC(CSwitchCtrl, CButton)

    BEGIN_MESSAGE_MAP(CSwitchCtrl, CButton)
        ON_WM_PAINT()
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CSwitchCtrl::CSwitchCtrl()
        : m_state(FALSE)
    {
    }

    CSwitchCtrl::~CSwitchCtrl()
    {
    }

    BOOL CSwitchCtrl::GetState() const
    {
        return m_state;
    }

    void CSwitchCtrl::SetState(BOOL state)
    {
        m_state = state;
        Invalidate();
    }

    void CSwitchCtrl::OnLButtonUp(
        UINT nFlags,
        CPoint point)
    {
        m_state = !m_state;

        Invalidate();

        GetParent()->SendMessage(
            WM_COMMAND,
            MAKEWPARAM(GetDlgCtrlID(), BN_CLICKED),
            (LPARAM)m_hWnd);

        CButton::OnLButtonUp(nFlags, point);
    }
    
    void CSwitchCtrl::OnPaint()
    {
        CPaintDC dc(this);

        CRect rc;
        GetClientRect(&rc);

        dc.SetBkMode(TRANSPARENT);

        int width = rc.Width();
        int height = rc.Height();

        int radius = height;

        //
        // Track
        //
        CBrush trackBrush(
            m_state ?
            RGB(0,120,215) :
            RGB(180,180,180));

        CPen pen(PS_SOLID, 1, RGB(120,120,120));

        auto oldBrush = dc.SelectObject(&trackBrush);
        auto oldPen = dc.SelectObject(&pen);

        dc.RoundRect(rc, CPoint(radius, radius));

        //
        // Thumb
        //
        int margin = 2;

        int thumbSize = height - margin * 2;

        int thumbX =
            m_state ?
            width - thumbSize - margin :
            margin;

        CRect thumbRect(
            thumbX,
            margin,
            thumbX + thumbSize,
            margin + thumbSize);

        CBrush thumbBrush(RGB(255,255,255));

        dc.SelectObject(&thumbBrush);

        dc.Ellipse(thumbRect);

        dc.SelectObject(oldBrush);
        dc.SelectObject(oldPen);
    }
}
