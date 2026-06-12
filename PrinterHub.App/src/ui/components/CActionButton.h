#pragma once

namespace PrinterHub::App
{
    enum class ButtonStyle
    {
        Normal,
        Primary,
        Success,
        Danger
    };

    class CActionButton : public CButton
    {
        DECLARE_DYNAMIC(CActionButton)

    protected:
        DECLARE_MESSAGE_MAP()
        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg LRESULT OnMouseLeave(WPARAM, LPARAM);
        afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    public:
        CActionButton();
        void PreSubclassWindow() override;
        afx_msg void OnBtnClicked();
        void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) override;
        COLORREF DarkenColor(COLORREF color, float factor) const;
        COLORREF LightenColor(COLORREF color, float factor) const;
        COLORREF GetContrastColor(COLORREF bgColor) const;

        COLORREF GetBackgroundColorByStyle(ButtonStyle style) const;
        void Initialize(UINT ID, CWnd* parent,
                        std::function<void()> clickHandler = nullptr,
                        ButtonStyle style = ButtonStyle::Normal,
                        const CString& text = _T("")
        );
        void OnButtonClicked(std::function<void()> clickHandler);
        void SetText(const CString& text);
        void SetStyle(ButtonStyle style);
        void SetInteractive(bool interactive);

    private:
        ButtonStyle m_style;
        COLORREF m_backgroundColor;
        CString m_text;
        std::function<void()> m_clickHandler;
        bool m_bHover = false;
        bool m_bPressed = false;
        bool m_bIsInteractive = true;
    };
}
