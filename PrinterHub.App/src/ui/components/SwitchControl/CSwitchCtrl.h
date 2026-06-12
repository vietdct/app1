#pragma once

namespace  PrinterHub::App
{
    class CSwitchCtrl : public CButton
    {
        DECLARE_DYNAMIC(CSwitchCtrl)

public:
        CSwitchCtrl();
        virtual ~CSwitchCtrl();

    public:
        BOOL GetState() const;
        void SetState(BOOL state);

    protected:
        afx_msg void OnPaint();
        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        BOOL m_state;
    };
}
